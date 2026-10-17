#pragma GCC optimize("O3,unroll-loops,fast-math")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <array>
#include <cassert>
#include <concepts>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <iostream>
#include <type_traits>
#include <vector>

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

template <u64 value>
using UintForValue = std::conditional_t<
    value < (1ULL << 8),
    u8,
    std::conditional_t<
        value < (1ULL << 16),
        u16,
        std::conditional_t<value < (1ULL << 32), u32, u64>>>;

struct RadixSortStorage {
    template <std::unsigned_integral I, u32 capacity>
    alignas(64) inline static I scratch[capacity];

    alignas(64) inline static u8 counts[sizeof(u32) << 16];
};

template <
    u32 key_bits,
    u32 capacity = 100'001,
    std::unsigned_integral I,
    typename Init,
    typename Proj>
[[nodiscard, gnu::target("bmi2,avx2"), gnu::no_sanitize_address, gnu::flatten]] I*
adaptive_sort_indices_by(I* __restrict indices, u32 n, Init init, Proj proj, bool& already_sorted) noexcept {
    using Key = std::remove_cvref_t<std::invoke_result_t<Proj&, I>>;
    static_assert(std::unsigned_integral<Key>);

    auto sort = [&]<u32 bits> [[gnu::target("bmi2,avx2"), gnu::no_sanitize_address, gnu::flatten]] () -> I* {
        using Count = UintForValue<capacity>;
        constexpr u32 radix = 1u << bits;
        constexpr u32 passes = bits ? (key_bits + bits - 1) / bits : 0;
        auto* __restrict counts = reinterpret_cast<Count*>(RadixSortStorage::counts);

        if constexpr (bits) {
            constexpr u32 last_radix = 1u << (key_bits - (passes - 1) * bits);
            constexpr u32 total_counts = (passes - 1) * radix + last_radix;
            std::memset(counts, 0, total_counts * sizeof(Count));
        }

        Key prev_key = 0;
        bool sorted_flag = true;

        for (u32 i = 0; i != n; ++i) {
            const I index = static_cast<I>(i);
            indices[i] = index;
            const Key key = init(index);
            if (key < prev_key) sorted_flag = false;
            prev_key = key;

            if constexpr (bits) {
                #pragma GCC unroll 8
                for (u32 pass = 0; pass < passes; ++pass) {
                    ++counts[pass * radix + ((key >> (pass * bits)) & (radix - 1))];
                }
            }
        }

        if (sorted_flag) {
            already_sorted = true;
            return indices;
        }

        if constexpr (!bits) {
            std::sort(indices, indices + n, [&](I lhs, I rhs) {
                return proj(lhs) < proj(rhs);
            });
            return indices;
        } else {
            constexpr u32 last_radix = 1u << (key_bits - (passes - 1) * bits);
            I* __restrict src = indices;
            I* __restrict dst = RadixSortStorage::scratch<I, capacity>;
            auto* __restrict all_counts = counts;

            for (u32 pass = 0; pass < passes; ++pass) {
                counts = all_counts + pass * radix;
                const u32 shift = pass * bits;
                const u32 limit = (pass + 1 == passes) ? last_radix : radix;

                if (counts[(proj(src[0]) >> shift) & (radix - 1)] == n) {
                    continue;
                }

                Count sum = 0;
                for (u32 i = 0; i < limit; ++i) {
                    Count c = counts[i];
                    counts[i] = sum;
                    sum += c;
                }
                for (u32 pos = 0; pos < n; ++pos) {
                    const I index = src[pos];
                    const Key digit = (proj(index) >> shift) & (radix - 1);
                    dst[counts[digit]++] = index;
                }
                std::swap(src, dst);
            }
            return src;
        }
    };

    if (n < 192)  return sort.template operator()<0>();
    if (n < 1024) return sort.template operator()<std::min(8u, key_bits)>();
    if (n < 8192) return sort.template operator()<std::min(10u, key_bits)>();
    return sort.template operator()<std::min(13u, key_bits)>();
}

#ifndef LC_LOCAL_BUILD
static const auto _fast_io = []() noexcept {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
    return 0;
}();
#endif

class Solution {
public:
    inline static constexpr auto kDigitSums = [] {
        std::array<u8, 100'000> table{};
        auto* data = table.data();
        for (u32 i = 1; i != table.size(); ++i) {
            data[i] = static_cast<u8>(data[i / 10] + (i % 10));
        }
        return table;
    }();

    [[nodiscard, gnu::target("bmi2,avx2"), gnu::always_inline, gnu::no_sanitize_address, gnu::flatten]]
    static constexpr u8 digitSum(u32 x) noexcept {
        return static_cast<u8>(kDigitSums[x % 100'000U] + kDigitSums[x / 100'000U]);
    }

    alignas(64) inline static u64 keys[100'000];
    alignas(64) inline static u8 sorted_storage[sizeof(u32) * 100'000];

    template <u32 kMaxN>
    [[gnu::target("bmi2,avx2"), gnu::no_sanitize_address, gnu::flatten]]
    static u32 impl(const std::vector<int>& nums) noexcept {
        using Index = UintForValue<kMaxN>;
        auto* __restrict sorted = reinterpret_cast<Index*>(sorted_storage);
        const auto* __restrict a = reinterpret_cast<const u32*>(nums.data());
        const u32 n = static_cast<u32>(nums.size());

        auto init = [a] [[gnu::target("bmi2,avx2"), gnu::always_inline, gnu::no_sanitize_address]] (Index i) noexcept -> u64 {
            const u32 v = a[i];
            const u64 k = (static_cast<u64>(digitSum(v)) << 30) | v;
            keys[i] = k;
            return k;
        };

        auto proj = [] [[gnu::always_inline, gnu::no_sanitize_address]] (Index i) noexcept -> u64 {
            return keys[i];
        };

        bool already_sorted = false;
        sorted = adaptive_sort_indices_by<37, kMaxN>(sorted, n, init, proj, already_sorted);
        if (already_sorted) return 0;

        u32 num_swaps = 0;
        for (u32 i = 0; i != n; ++i) {
            if (sorted[i] == i) continue;
            u32 j = i;
            do {
                const u32 next = sorted[j];
                sorted[j] = static_cast<Index>(j);
                j = next;
                ++num_swaps;
            } while (j != i);
            --num_swaps;
        }

        return num_swaps;
    }

    [[gnu::target("bmi2,avx2"), gnu::no_sanitize_address, gnu::flatten]]
    int minSwaps(const std::vector<int>& nums) const noexcept {
        const size_t n = nums.size();
        if (n <= 1) return 0;
        if (n <= 255)    return static_cast<int>(impl<255>(nums));
        if (n <= 65'535) return static_cast<int>(impl<65'535>(nums));
        return static_cast<int>(impl<100'000>(nums));
    }
};
