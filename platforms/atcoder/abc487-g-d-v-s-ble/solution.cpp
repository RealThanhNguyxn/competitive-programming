#include <algorithm>
#include <bit>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int64_t> a(n), b(n);
    int64_t lo = 0, sum_b = 0, max_a = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> b[i];
        lo = max(lo, a[i] * b[i]);
        sum_b += b[i];
        max_a = max(max_a, a[i]);
    }

    const int64_t hi_limit = max_a * sum_b;
    const int m = 1 << n;

    vector<int64_t> lcms(m, 1);
    vector<int64_t> req(m, 0);
    struct Active {
        int mask;
        int64_t lcm;
        int sign;
    };
    vector<Active> active;
    active.reserve(m);

    for (int mask = 1; mask < m; ++mask) {
        int bit = countr_zero(static_cast<unsigned>(mask));
        int prev = mask ^ (1 << bit);
        req[mask] = req[prev] + b[bit];

        int64_t p = lcms[prev];
        if (p > hi_limit) {
            lcms[mask] = hi_limit + 1;
        } else {
            int64_t g = gcd(p, a[bit]);
            int64_t q = p / g;
            if (q > hi_limit / a[bit]) {
                lcms[mask] = hi_limit + 1;
            } else {
                lcms[mask] = q * a[bit];
                int sign = (popcount(static_cast<unsigned>(mask)) & 1) ? 1 : -1;
                active.push_back({mask, lcms[mask], sign});
            }
        }
    }

    vector<int64_t> f(m);

    auto check = [&](int64_t mid) -> bool {
        fill(f.begin(), f.end(), 0);
        for (const auto& e : active) {
            if (e.lcm <= mid) {
                f[e.mask] = e.sign * (mid / e.lcm);
            }
        }
        for (int i = 0; i < n; ++i) {
            int step = 1 << i;
            for (int base = 0; base < m; base += step << 1) {
                for (int j = 0; j < step; ++j) {
                    f[base + step + j] += f[base + j];
                }
            }
        }
        for (int mask = 1; mask < m; ++mask) {
            if (f[mask] < req[mask]) return false;
        }
        return true;
    };

    int64_t hi = hi_limit;
    while (lo < hi) {
        int64_t mid = lo + ((hi - lo) >> 1);
        if (check(mid)) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }

    cout << lo << '\n';
    return 0;
}
