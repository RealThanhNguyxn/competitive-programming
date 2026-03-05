class Solution {
public:
    bool validPartition(vector<int>& nums) {
         int n=nums.size();
         vector<bool> dp(n,false);
         if(nums[1]==nums[0]) dp[1]=true;
         if(n>=3&&((nums[0]==nums[1]&&nums[1]==nums[2])||(nums[1]-nums[0]==1&&nums[2]-nums[1]==1))) dp[2]=true;
         for(int i=3;i<n;i++){
         if(nums[i]==nums[i-1]) dp[i]=true&dp[i-2];
         if(((nums[i]==nums[i-1]&&nums[i-1]==nums[i-2])||(nums[i]-nums[i-1]==1&&nums[i-1]-nums[i-2]==1))) dp[i]=dp[i]|dp[i-3];
         }
         return dp[n-1];
    }
};
