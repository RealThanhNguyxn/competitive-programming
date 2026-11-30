#include <bits/stdc++.h>
using namespace std;

static inline bool is_pow2(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        if (is_pow2(n)) {
            cout << -1 << '\n';
            continue;
        }

        vector<int> p(n + 1, 0);

        if (n % 2 == 1) {
            // Odd n: direct construction works for all i=1..n-1
            p[1] = n - 1;
            for (int k = 1; k <= (n - 1) / 2; k++) p[2 * k] = 2 * k + 1;
            for (int k = 1; k <= (n - 3) / 2; k++) p[2 * k + 1] = 2 * k;
            p[n] = 1;
        } else {
            // Even n: start from C1 construction, then swap p1 and pr where n = 2^x + r
            p[1] = n;
            for (int k = 1; k <= n / 2 - 1; k++) {
                p[2 * k] = 2 * k + 1;
                p[2 * k + 1] = 2 * k;
            }
            p[n] = 1;

            int hi = 1;
            while ((hi << 1) <= n) hi <<= 1;   // hi = 2^x
            int r = n - hi;                    // 1 <= r < hi (and for even n, r is even)

            swap(p[1], p[r]);
        }

        for (int i = 1; i <= n; i++) {
            cout << p[i] << (i == n ? '\n' : ' ');
        }
    }
    return 0;
}