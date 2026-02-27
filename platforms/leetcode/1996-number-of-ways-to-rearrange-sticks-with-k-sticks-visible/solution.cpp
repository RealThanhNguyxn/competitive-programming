class Solution {
public:
    int rearrangeSticks(int n, int k) {
        const int MOD = 1000000007;

        // dp[i][j]: ways to arrange i sticks with exactly j visible
        vector<vector<int>> dp(n + 1, vector<int>(k + 1, 0));

        // Base case
        dp[0][0] = 1;

        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= k; ++j) {
                long long waysVisible = dp[i - 1][j - 1];
                long long waysHidden  = 1LL * dp[i - 1][j] * (i - 1);
                dp[i][j] = (waysVisible + waysHidden) % MOD;
            }
        }
        return dp[n][k];
    }
};
