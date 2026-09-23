class Solution {
    public:
        int minOperations(std::vector<int>& nums, int x) {
        int n = nums.size();

        // Calculate total sum
        int totalSum = 0;
        for (int num : nums) {
            totalSum += num;
        }

        int target = totalSum - x;

        // If target is negative, impossible
        if (target < 0) {
            return -1;
        }

        // If target is 0, we need to remove all elements
        if (target == 0) {
            return n;
        }

        int left = 0;
        int sum = 0;
        int maxLength = -1;

        // Sliding window
        for (int right = 0; right < n; right++) {
            sum += nums[right];

            // Shrink window if sum becomes too large
            while (sum > target) {
                sum -= nums[left];
                left++;
            }

            // Found a subarray with target sum
            if (sum == target) {
                maxLength = std::max(maxLength, right - left + 1);
            }
        }

        // If no valid subarray exists
        if (maxLength == -1) {
            return -1;
        }

        return n - maxLength;
    }
};
