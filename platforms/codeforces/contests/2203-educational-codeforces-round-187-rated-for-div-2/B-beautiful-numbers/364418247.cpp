#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long x;
        cin >> x;
        string s = to_string(x);
        int L = (int)s.size();
        vector<int> d(L);
        for (int i = 0; i < L; ++i) d[i] = s[i] - '0';

        const int MAXS = 9;
        const int NEG = -1e9;

        vector<vector<int>> dp(L + 1, vector<int>(MAXS + 1, NEG));
        dp[0][0] = 0;

        for (int i = 0; i < L; ++i) {
            for (int sum = 0; sum <= MAXS; ++sum) {
                if (dp[i][sum] < 0) continue;

                int lo = (i == 0 ? 1 : 0);
                int hi = 9;
                for (int v = lo; v <= hi; ++v) {
                    if (sum + v > MAXS) continue;
                    dp[i + 1][sum + v] = max(dp[i + 1][sum + v],
                                            dp[i][sum] + (v == d[i] ? 1 : 0));
                }
            }
        }

        int bestKeep = 0;
        for (int S = 1; S <= 9; ++S) bestKeep = max(bestKeep, dp[L][S]);

        cout << (L - bestKeep) << '\n';
    }
    return 0;
}