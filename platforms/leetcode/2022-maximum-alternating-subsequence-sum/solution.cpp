class Solution {
public:
    long long dp[100001][2];
    long long solve(vector<int>&nums,int i,bool flag){
        if(i>=nums.size())return 0;
        if(dp[i][flag]!=-1)return dp[i][flag];
        int val=nums[i];
        if(flag==false){
            val=-val;
        }
        long long take=val+solve(nums,i+1,!flag);
        long long nottake=solve(nums,i+1,flag);
        return dp[i][flag]=max(take,nottake);
    }
    long long maxAlternatingSum(vector<int>& nums) {
        memset(dp,-1,sizeof(dp));
        return solve(nums,0,true);
    }
};
