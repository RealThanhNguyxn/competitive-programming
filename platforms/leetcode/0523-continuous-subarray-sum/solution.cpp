class Solution {
public:
    bool checkSubarraySum(vector<int>& nums, int k) {
        // Map from prefixSum remainder to the first index where it appeared.
        // Remainder 0 at index -1 handles subarrays starting at index 0.
        unordered_map<int,int> remainderMap;
        remainderMap[0] = -1;

        long long prefixSum = 0;

        for (int i = 0; i < nums.size(); ++i) {
            prefixSum += nums[i];

            // Only take mod when k != 0
            int remainder = (k != 0) ? (prefixSum % k) : prefixSum;

            // If we've seen this remainder before,
            // check if distance >= 2 (length >= 2)
            if (remainderMap.count(remainder)) {
                if (i - remainderMap[remainder] > 1) {
                    return true;
                }
            } else {
                // Record earliest appearance of this remainder
                remainderMap[remainder] = i;
            }
        }

        return false;
    }
};
