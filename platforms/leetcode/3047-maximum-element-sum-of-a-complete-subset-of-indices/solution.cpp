class Solution {
public:
    long long maximumSum(vector<int>& nums) {
        const int n = nums.size();
        long long res = 0;
        for(long long i = 1; i <= n; ++i){
            long long curr = 0;
            for(int j = 1; i * j * j <= n; ++j){
                curr += nums[i * j * j - 1];
                res = max(res , curr);
            }
        }
        return res;
    }
};
