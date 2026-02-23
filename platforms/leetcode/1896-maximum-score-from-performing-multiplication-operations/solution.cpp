class Solution {
public:
    int maximumScore(vector<int>& nums, vector<int>& multipliers) {
        const int n = nums.size(), m = multipliers.size();
        vector<int> dp(m + 1, 0);
        for (int k = m - 1; k >= 0; --k) {
            for (int left = 0; left <= k; ++left) {
                int right = n - 1 - (k - left);
                int takeLeft = nums[left] * multipliers[k] + dp[left + 1];
                int takeRight = nums[right] * multipliers[k] + dp[left];
                dp[left] = max(takeLeft, takeRight);
            }
        }
        return dp[0];
    }
};
