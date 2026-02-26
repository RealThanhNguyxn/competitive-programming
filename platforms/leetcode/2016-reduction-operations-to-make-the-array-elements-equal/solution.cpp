class Solution {
public:
    int reductionOperations(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        long long ans = 0;
        long long cnt = 0;
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i] != nums[i - 1]) {
                cnt++;
            }
            ans += cnt;
        }
        return (int)ans;
    }
};
