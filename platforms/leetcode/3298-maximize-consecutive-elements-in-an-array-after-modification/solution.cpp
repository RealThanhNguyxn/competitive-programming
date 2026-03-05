class Solution {
public:
    int maxSelectedElements(vector<int>& nums) {
        sort (nums.begin(), nums.end());
        
        int n = nums.size();
        vector<int> dp(1e6+2, 0);
        
        for (int j = n-1; j >= 0; j --) {
            dp[nums[j]] = max(dp[nums[j]], 1+dp[nums[j]+1]);
            dp[nums[j]+1] = max(dp[nums[j]+1], 1+dp[nums[j]+2]);
        }
        
        int ans = 0;
        for (auto i : dp) ans = max(ans, i);
        return ans;
    }
};
