#include <vector>
#include <bitset>

class Solution {
public:
    int sumCounts(std::vector<int>& nums) {
        int n = nums.size();
        int totalSum = 0;
        
        for (int i = 0; i < n; ++i) {
            std::bitset<101> seen; // Tối ưu bộ nhớ cực đại với bitset (chỉ tốn vài byte)
            int distinct = 0;
            for (int j = i; j < n; ++j) {
                if (!seen.test(nums[j])) {
                    seen.set(nums[j]);
                    distinct++;
                }
                totalSum += distinct * distinct;
            }
        }
        return totalSum;
    }
};
