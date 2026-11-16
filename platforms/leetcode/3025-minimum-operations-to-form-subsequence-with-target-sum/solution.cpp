class Solution {
public:
    int minOperations(vector<int>& nums, int target) {
        long long total = 0;
        vector<long long> count(32, 0);
        for (int value : nums) {
            total += value;
            if (value > 0) {
                count[__builtin_ctz(value)]++;
            }
        }
        if (total < target) {
            return -1;
        }
        int operations = 0;
        for (int bit = 0; bit < 31; bit++) {
            if ((target >> bit) & 1) {
                if (count[bit] == 0) {
                    int higher = bit + 1;
                    while (higher < 32 && count[higher] == 0) {
                        higher++;
                    }
                    for (int level = higher; level > bit; level--) {
                        count[level]--;
                        count[level - 1] += 2;
                        operations++;
                    }
                }
                count[bit]--;
            }
            count[bit + 1] += count[bit] / 2;
        }
        return operations;
    }
};
