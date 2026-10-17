#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MOD = 998244353;
const int MAXN = 105;

ll h[MAXN][MAXN];
ll p[MAXN][MAXN][MAXN];
ll cnt[MAXN][MAXN];
ll dp[MAXN][MAXN];

void solve() {
    int N;
    ll K;
    cin >> N >> K;

    ll r = K - 1;
    ll a = (2 - K + MOD) % MOD;

    // H_1(z) = 1 / (1 - r*z)
    h[1][0] = 1;
    for (int d = 1; d <= N; ++d) {
        h[1][d] = h[1][d - 1] * r % MOD;
    }

    // H_{t+1}(z) = H_t(z) / ((1-r*z)(1+z))
    for (int t = 1; t < N; ++t) {
        for (int d = 0; d <= N; ++d) {
            ll val = h[t][d];

            if (d >= 1) {
                val = (val - a * h[t + 1][d - 1]) % MOD;
            }

            if (d >= 2) {
                val = (val + r * h[t + 1][d - 2]) % MOD;
            }

            h[t + 1][d] = (val + MOD) % MOD;
        }
    }

    // p[t][j][d] = [z^d] H_t(z) * (1 + a*z)^j
    for (int t = 1; t <= N; ++t) {
        for (int d = 0; d <= N; ++d) {
            p[t][0][d] = h[t][d];
        }

        for (int j = 1; j < t; ++j) {
            for (int d = 0; d <= N; ++d) {
                ll val = p[t][j - 1][d];

                if (d >= 1) {
                    val = (val + a * p[t][j - 1][d - 1]) % MOD;
                }

                p[t][j][d] = val;
            }
        }
    }

    // cnt[n][t]: number of sequences of length n
    // whose length after one operation is t.
    // dp[n][t]: sum of their scores.
    for (int n = 1; n <= N; ++n) {
        // Constant sequences.
        cnt[n][n] = K % MOD;
        dp[n][n] = 0;

        for (int t = 1; t < n; ++t) {
            ll countSum = 0;
            ll scoreSum = 0;

            for (int s = 1; s <= t; ++s) {
                int d = n - 2 * t + s;

                if (d < 0) continue;

                ll ways = p[t][s - 1][d];

                countSum =
                    (countSum + cnt[t][s] * ways) % MOD;

                scoreSum =
                    (scoreSum + dp[t][s] * ways) % MOD;
            }

            cnt[n][t] = countSum;
            dp[n][t] = (countSum + scoreSum) % MOD;
        }
    }

    ll ans = 0;

    for (int t = 1; t <= N; ++t) {
        ans = (ans + dp[N][t]) % MOD;
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
