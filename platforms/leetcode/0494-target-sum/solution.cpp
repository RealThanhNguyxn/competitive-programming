class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int S = accumulate(nums.begin(), nums.end(), 0);
        
        // Early checks
        if (S < abs(target) || (S + target) % 2 != 0)
            return 0;
        
        int subsetSum = (S + target) / 2;
        
        vector<int> dp(subsetSum + 1, 0);
        dp[0] = 1;  // 1 way to make sum 0
        
        for (int num : nums) {
            for (int j = subsetSum; j >= num; --j) {
                dp[j] += dp[j - num];
            }
        }
        
        return dp[subsetSum];
    }
};
