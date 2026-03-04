#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int rob(vector<int>& nums) {
        // Edge case: empty input
        if (nums.empty()) {
            return 0;
        }
        
        // prev2 tracks the max money robbed up to house i-2
        // prev1 tracks the max money robbed up to house i-1
        int prev2 = 0;
        int prev1 = 0;
        
        for (int current_house_value : nums) {
            // Calculate the max money if we are at the current house
            int current_max = max(prev1, prev2 + current_house_value);
            
            // Shift the variables for the next iteration
            prev2 = prev1;
            prev1 = current_max;
        }
        
        // prev1 holds the max money robbed for the entire street
        return prev1;
    }
};
