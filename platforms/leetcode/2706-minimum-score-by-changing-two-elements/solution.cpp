class Solution {
public:
    int minimizeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int size = nums.size();
        int removeTwoSmallest = nums[size - 1] - nums[2];
        int removeTwoLargest = nums[size - 3] - nums[0];
        int removeOneFromEachEnd = nums[size - 2] - nums[1];
        return min({removeTwoSmallest, removeTwoLargest, removeOneFromEachEnd});
    }
};
