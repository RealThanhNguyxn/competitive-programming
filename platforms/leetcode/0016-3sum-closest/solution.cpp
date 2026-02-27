class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {

        sort(nums.begin(), nums.end());
        int n = nums.size();

        // Initialize closest sum with a sum of first 3
        int closest = nums[0] + nums[1] + nums[2];

        for (int i = 0; i < n - 2; i++) {
            int left = i + 1, right = n - 1;

            while (left < right) {
                int current = nums[i] + nums[left] + nums[right];

                // Update closest if this is more accurate
                if (abs(current - target) < abs(closest - target)) {
                    closest = current;
                }

                // Move pointers
                if (current < target) {
                    left++;
                } else if (current > target) {
                    right--;
                } else {
                    // Exact match
                    return current;
                }
            }
        }

        return closest;
    }
};
