#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tc;
    cin >> tc;
    while (tc--) {
        int n;
        cin >> n;
        vector<int> t(n + 1);
        for (int i = 1; i <= n; i++) cin >> t[i];

        vector<int> dp(n + 1, 0);
        dp[0] = 1;

        // For each start l, build prefix-function for suffix t[l..n]
        // Then for each r>=l, substring t[l..r] is borderless iff pi[len]==0.
        for (int l = 1; l <= n; l++) {
            int len = n - l + 1;
            vector<int> s(len + 1);
            for (int i = 1; i <= len; i++) s[i] = t[l + i - 1];

            vector<int> pi(len + 1, 0);
            for (int i = 2; i <= len; i++) {
                int j = pi[i - 1];
                while (j > 0 && s[i] != s[j + 1]) j = pi[j];
                if (s[i] == s[j + 1]) ++j;
                pi[i] = j;
            }

            for (int r = l; r <= n; r++) {
                int L = r - l + 1;
                if (pi[L] == 0) {
                    int add = dp[l - 1];
                    int &x = dp[r];
                    x += add;
                    if (x >= MOD) x -= MOD;
                }
            }
        }

        cout << dp[n] << '\n';
    }
    return 0;
}