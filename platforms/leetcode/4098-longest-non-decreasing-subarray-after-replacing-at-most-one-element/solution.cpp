class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> fromLeft(n, 1), fromRight(n, 1);
        for(int i = 1;i < n;i++) {
            if(nums[i] >= nums[i-1]) fromLeft[i] = fromLeft[i-1] + 1;
        } // counting longest non-decreasing subarray length from left
        for(int i = n-2;i >= 0;i--) {
            if(nums[i] <= nums[i+1]) fromRight[i] = fromRight[i+1] + 1;
        } //counting longest non-decreasing subarray length from left
        int ans = 1;
        if(n > 1) ans = max({ans, fromLeft[n-2]+1, fromRight[1]+1});
        for(int i = 1;i < n-1;i++) {
            if(nums[i-1] <= nums[i+1]) {
                ans = max(ans, fromLeft[i-1]+fromRight[i+1]+1);
            } // merging length of left + right + 1 by changing atmost one element
            ans = max(ans, fromLeft[i]+1);
            ans = max(ans, fromRight[i]+1);
        }
        return ans;
    }
};
