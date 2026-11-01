#include <vector>
#include <algorithm>

class Solution {
public:
    int minMoves(const std::vector<int>& nums) {
        long long sum = 0;
        long long min_val = nums[0];
        
        for (int x : nums) {
            sum += x;
            if (x < min_val) {
                min_val = x;
            }
        }
        
        return static_cast<int>(sum - min_val * nums.size());
    }
};
