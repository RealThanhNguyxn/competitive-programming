#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

bool check(int64 n, int64 b, int p) {
    while (n) {
        int64 r = n % b;
        n /= b;
        for (int i = 1; i < p; ++i) {
            if (n % b != r) return false;
            n /= b;
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int64 n;
        cin >> n;

        int64 ans = 0;

        // Case 1: p = 2
        for (int64 x = 1; x * x <= n; ++x) {
            if (n % x != 0) continue;

            auto try_divisor = [&](int64 d) {
                if (d >= 3) {           // b = d - 1 >= 2
                    int64 b = d - 1;
                    if (check(n, b, 2)) ++ans;
                }
            };

            try_divisor(x);
            if (x * x != n) try_divisor(n / x);
        }

        // Case 2: p >= 3
        for (int64 b = 2; 1 + b + (i128)b * b <= n; ++b) {
            i128 sum = 1 + b + (i128)b * b; // p = 3
            int p = 3;

            while (sum <= n) {
                int64 s = (int64)sum;
                if (n % s == 0 && check(n, b, p)) ++ans;

                ++p;
                sum = sum * b + 1; // next geometric sum
            }
        }

        cout << ans << '\n';
    }

    return 0;
}