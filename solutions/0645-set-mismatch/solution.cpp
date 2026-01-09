#include <vector>
#include <cmath>
using namespace std;

class Solution {
public:
    vector<int> findErrorNums(vector<int>& nums) {
        int dup = -1, miss = -1;

        for (int x : nums) {
            int idx = abs(x) - 1;
            if (nums[idx] < 0) dup = abs(x);
            else nums[idx] = -nums[idx];
        }

        for (int i = 0; i < (int)nums.size(); i++) {
            if (nums[i] > 0) {
                miss = i + 1;
                break;
            }
        }

        return {dup, miss};
    }
};

