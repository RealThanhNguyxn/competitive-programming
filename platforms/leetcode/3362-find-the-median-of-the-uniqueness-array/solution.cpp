class Solution {
public:
    int medianOfUniquenessArray(vector<int>& nums) {
        int size = nums.size();
        long long totalSubarrays = 1LL * size * (size + 1) / 2;
        long long targetCount = (totalSubarrays + 1) / 2;
        int maxValue = 0;
        for (int value : nums) {
            maxValue = max(maxValue, value);
        }
        vector<int> frequency(maxValue + 1, 0);
        int totalDistinct = 0;
        for (int value : nums) {
            if (frequency[value] == 0) {
                totalDistinct++;
            }
            frequency[value]++;
        }
        fill(frequency.begin(), frequency.end(), 0);
        vector<int> stamp(maxValue + 1, 0);
        int stampId = 0;
        int low = 1;
        int high = totalDistinct;
        while (low < high) {
            int middle = low + (high - low) / 2;
            stampId++;
            if (countSubarraysWithAtMostDistinct(nums, middle, frequency, stamp,
                                                 stampId) >= targetCount) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }
        return low;
    }

private:
    long long countSubarraysWithAtMostDistinct(const vector<int>& nums,
                                               int limit,
                                               vector<int>& frequency,
                                               vector<int>& stamp,
                                               int stampId) {
        long long total = 0;
        int distinct = 0;
        int left = 0;
        int size = nums.size();
        for (int right = 0; right < size; right++) {
            int value = nums[right];
            if (stamp[value] != stampId) {
                stamp[value] = stampId;
                frequency[value] = 0;
            }
            if (frequency[value] == 0) {
                distinct++;
            }
            frequency[value]++;
            while (distinct > limit) {
                int leftValue = nums[left];
                frequency[leftValue]--;
                if (frequency[leftValue] == 0) {
                    distinct--;
                }
                left++;
            }
            total += right - left + 1;
        }
        return total;
    }
};
