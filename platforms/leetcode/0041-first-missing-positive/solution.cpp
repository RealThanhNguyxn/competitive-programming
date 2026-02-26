class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = nums.size();

        // Phase 1: Place each number in its correct place
        // For number x where 1 <= x <= n,
        // we want x at index (x - 1).
        for (int i = 0; i < n; ++i) {
            // While current number is in range [1, n]
            // and not at its correct position,
            // swap it to the correct position.
            while (nums[i] > 0 && nums[i] <= n 
                   && nums[i] != nums[nums[i] - 1]) {
                int correctIndex = nums[i] - 1;
                swap(nums[i], nums[correctIndex]);
            }
        }

        // Phase 2: Scan for the first place where
        // nums[i] != i + 1.
        for (int i = 0; i < n; ++i) {
            if (nums[i] != i + 1) {
                return i + 1;
            }
        }

        // If all values from 1 to n are present,
        // then the missing positive is n + 1.
        return n + 1;
    }
};
