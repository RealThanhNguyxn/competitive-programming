#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

static inline int grundy_single(uint64_t x) {
    // valid here because transformed X is always >= 2
    int tz = __builtin_ctzll(x);
    if (tz & 1) return 0;
    return 1 + (__builtin_popcountll(x) & 1);
}

// count of X in [1..y] such that g(X)=0
// equivalently: count of numbers with an odd number of trailing zeros
static inline int64 count_zero(int64 y) {
    if (y < 2) return 0;
    int64 ans = 0;
    i128 cur = 2; // 2^(2k+1)
    while (cur <= y) {
        ans += (int64)(((i128)y + cur) / (cur << 1));
        cur <<= 2; // multiply by 4
    }
    return ans;
}

// XOR of g(L) ^ g(L+1) ^ ... ^ g(R) in the normalized game
static inline int xor_grundy_range(int64 L, int64 R) {
    if (L > R) return 0;

    auto pref = [&](int64 x) -> pair<int64, int64> {
        if (x < 2) return {0, 0};
        int64 z = count_zero(x);
        // among [2..x]:
        // count(1) = (x - z) / 2
        // count(2) = (x - 1 - z) / 2
        int64 ones = (x - z) / 2;
        int64 twos = (x - 1 - z) / 2;
        return {ones, twos};
    };

    auto [oR, tR] = pref(R);
    auto [oL, tL] = pref(L - 1);

    int ans = 0;
    if ((oR - oL) & 1) ans ^= 1;
    if ((tR - tL) & 1) ans ^= 2;
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        int total_xor = 0;

        while (n--) {
            int64 a, b, c, l, r;
            cin >> a >> b >> c >> l >> r;

            int64 d = b - a;     // common difference
            int64 L = l - a;     // original y range
            int64 R = r - a;

            // q = floor(y / d)
            if (L / d == R / d) {
                // whole query lies inside one q-block
                if ((R - L + 1) & 1) {
                    total_xor ^= grundy_single((uint64_t)(L / d));
                }
                continue;
            }

            int64 first_full = (L + d - 1) / d; // first complete q-block
            int64 last_q = R / d;               // q of right partial block

            // middle full blocks: q in [first_full, last_q - 1]
            if ((d & 1) && first_full < last_q) {
                total_xor ^= xor_grundy_range(first_full, last_q - 1);
            }

            // left partial block: q = L / d
            if ((first_full * d - L) & 1) {
                total_xor ^= grundy_single((uint64_t)(L / d));
            }

            // right partial block: q = last_q
            if ((R - last_q * d + 1) & 1) {
                total_xor ^= grundy_single((uint64_t)last_q);
            }
        }

        cout << (total_xor ? "Bug" : "Feature") << '\n';
    }

    return 0;
}