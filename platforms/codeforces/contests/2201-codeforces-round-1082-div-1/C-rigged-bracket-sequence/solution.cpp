#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    // Precompute powers of 2 up to total n (<= 3e5)
    const int MAXN = 300000;
    vector<long long> pw2(MAXN + 1, 1);
    for (int i = 1; i <= MAXN; i++) pw2[i] = (pw2[i - 1] * 2) % MOD;

    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        // prefix balance
        vector<int> bal(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            bal[i] = bal[i - 1] + (s[i - 1] == '(' ? 1 : -1);
        }

        // dead[i] = first position >= i with bal[pos] <= 1, else n+1
        vector<int> dead(n + 2, n + 1);
        int nextLow = n + 1;
        for (int i = n; i >= 1; i--) {
            if (bal[i] <= 1) nextLow = i;
            dead[i] = nextLow;
        }

        vector<long long> expire(n + 3, 0), dp(n + 1, 0);
        long long sumClose = 0, sumOpen = 0;

        for (int i = 1; i <= n; i++) {
            sumOpen -= expire[i];
            sumOpen %= MOD;
            if (sumOpen < 0) sumOpen += MOD;

            dp[i] = (1 + sumClose + sumOpen) % MOD;

            if (s[i - 1] == ')') {
                sumClose += dp[i];
                sumClose %= MOD;
            } else {
                sumOpen += dp[i];
                sumOpen %= MOD;

                int lim = dead[i];
                if (lim <= n) {
                    expire[lim + 1] += dp[i];
                    expire[lim + 1] %= MOD;
                }
            }
        }

        long long ans = 0;
        for (int i = 1; i <= n; i++) {
            if (s[i - 1] == '(') {
                ans += pw2[i - 1];
            } else {
                ans += dp[i];
            }
            ans %= MOD;
        }
        cout << ans << '\n';
    }
    return 0;
}