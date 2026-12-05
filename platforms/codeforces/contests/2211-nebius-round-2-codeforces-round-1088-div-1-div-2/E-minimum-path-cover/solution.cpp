#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

static inline int64 lcm_ll(int64 a, int64 b) {
    return (int64)((i128)a / std::gcd(a, b) * b);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        vector<int> dp(n + 1, 0);
        vector<int64> val(n + 1, 1);

        // Input is given for j = n, n-1, ..., 1
        for (int u = n; u >= 1; --u) {
            int64 a;
            int k;
            cin >> a >> k;

            int sum_dp = 0;
            bool can_extend = false;
            int64 cur_lcm = 1;

            for (int i = 0; i < k; ++i) {
                int c;
                cin >> c;

                sum_dp += dp[c];
                int64 g = std::gcd(val[c], a);
                if (g > 1) {
                    can_extend = true;
                    cur_lcm = lcm_ll(cur_lcm, g);
                }
            }

            if (can_extend) {
                dp[u] = sum_dp;
                val[u] = cur_lcm;
            } else {
                dp[u] = sum_dp + 1;
                val[u] = a;
            }

            cout << dp[u] << '\n';
            cout.flush(); // statement asks to flush after each answer
        }
    }

    return 0;
}