class Solution {
    public:
    long long zeroFilledSubarray(vector<int>& nums) {
    long long total = 0;
    long long consecutiveZeros = 0;
    for (int value : nums) {
    if (value == 0) {
    ++consecutiveZeros;
    total += consecutiveZeros;
    } else {
    consecutiveZeros = 0;
    }
    }
    return total;
    }
    };
