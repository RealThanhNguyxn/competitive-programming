class Solution {
public:
    int minSubarray(vector<int>& nums, int p) {
        long long totalSum = 0;
        for (int x : nums) {
            totalSum += x;
        }

        // If total sum is already divisible by p, no need to remove anything
        int remainder = totalSum % p;
        if (remainder == 0) {
            return 0;
        }

        // Map of prefix_sum_mod -> last index where this mod was seen
        unordered_map<int, int> modIndex;
        modIndex[0] = -1;  // important base case

        int prefixMod = 0;
        int result = nums.size();

        for (int i = 0; i < nums.size(); ++i) {
            prefixMod = (prefixMod + nums[i]) % p;

            // Calculate which mod we would need
            int target = (prefixMod - remainder + p) % p;

            // If we've seen the target mod before,
            // update the length of the subarray that can be removed
            if (modIndex.find(target) != modIndex.end()) {
                result = min(result, i - modIndex[target]);
            }

            // Record (or update) the current prefix mod
            modIndex[prefixMod] = i;
        }

        // If result is not updated (equal to n), it's impossible
        return (result == nums.size() ? -1 : result);
    }
};
