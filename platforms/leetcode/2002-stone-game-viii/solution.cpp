class Solution {
public:
    int stoneGameVIII(vector<int>& stones) {
        int n = stones.size();
        
        int pre[n];
        pre[0] = stones[0];
        for(int i = 1; i < n; i++) {
            pre[i] = stones[i] + pre[i - 1];
        }
        
        int dp[n];
        // if only 2 elementts present then no choice but to select everything (as per problem state.)
        dp[n - 2] = pre[n - 1];
        
        
        // dp[i] = max diff when game starts at i --> [0...i]
        // let 1st player select till j --> i < j <= n - 1
        // second player would then have dp[j] --> since game starts now from j --> [0...j]
        // where in above stones[j] = pre[j]  (sum of stone till jth index)
        // dp[i] = max(pre[j] - dp[j]) over i < j <= n - 2
        
        // if we look at the relation max(pre[j] - dp[j]) : it is for j > i
        
        // and so while evaluating dp[i]
        // we iterate i from n - 3 to 0
        // it basically asks for max value obtained so far
        // which is always basically stored in dp[i + 1] (since we iterate one by one backwards)
        // and dp[i + 1] = max(pre[j] - dp[j]) for j > (i + 1)
		// above relation eventually evaluates to --> max(pre[i + 2] - dp[i + 2], dp[i + 2])
        // similar explanation goes for pre[i + 1] - dp[i + 1]
        // since we store max obtained value so far for it also (as we iterate one by one backwards)
        
        for(int i = n - 3; i >= 0; i--) {
            dp[i] = max(dp[i + 1], pre[i + 1] - dp[i + 1]);
        }
        
        return dp[0];
    }
};
