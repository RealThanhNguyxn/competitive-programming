#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

static inline int64 ceil_div(int64 a, int64 b) {
    return (a + b - 1) / b;
}

static bool ok(int64 s, int64 m, int64 n) {
    int64 lo = 0, hi = 0; // possible carry interval at current bit

    for (int k = 0; k < 63; ++k) {
        int sk = (s >> k) & 1LL;
        int mk = (m >> k) & 1LL;

        if (mk == 0) {
            // must use x = 0; require carry parity == sk
            int64 cmin = lo + (((lo & 1LL) == sk) ? 0 : 1);
            int64 cmax = hi - (((hi & 1LL) == sk) ? 0 : 1);
            if (cmin > cmax) return false;

            lo = (cmin - sk) / 2;
            hi = (cmax - sk) / 2;
        } else {
            // can choose x in [0..n] with parity depending on carry parity
            bool any = false;
            int64 nlo = (int64)4e18, nhi = -1;

            for (int p = 0; p <= 1; ++p) {
                // carries with parity p inside [lo..hi]
                int64 cmin = lo + (((lo & 1LL) == p) ? 0 : 1);
                int64 cmax = hi - (((hi & 1LL) == p) ? 0 : 1);
                if (cmin > cmax) continue;

                int need = sk ^ p;      // x parity
                int64 xmin = need;      // 0 or 1
                int64 xmax = ((n & 1LL) == need) ? n : (n - 1);
                if (xmax < xmin) continue;

                // newcarry = (c + x - sk)/2  (always integer here)
                int64 low = (int64)(((i128)cmin + xmin - sk) / 2);
                int64 high = (int64)(((i128)cmax + xmax - sk) / 2);

                nlo = min(nlo, low);
                nhi = max(nhi, high);
                any = true;
            }

            if (!any) return false;
            lo = nlo; hi = nhi;
        }
    }

    // After enough zero bits, only carry==0 can survive if feasible
    return lo == 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int64 s, m;
        cin >> s >> m;

        int64 lowbit = m & -m;
        if (s % lowbit != 0) {
            cout << -1 << '\n';
            continue;
        }

        int64 L = max<int64>(1, ceil_div(s, m)); // a_i <= m so n >= ceil(s/m)
        int64 R = s / lowbit;                    // always possible with lowbit repeated

        while (L < R) {
            int64 mid = (L + R) >> 1;
            if (ok(s, m, mid)) R = mid;
            else L = mid + 1;
        }
        cout << L << '\n';
    }
    return 0;
}