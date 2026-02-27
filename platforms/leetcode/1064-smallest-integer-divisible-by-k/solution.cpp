class Solution {
public:
    int smallestRepunitDivByK(int k) {
        // If k is divisible by 2 or 5, no repunit can be divisible by k
        if (k % 2 == 0 || k % 5 == 0) return -1;

        int remainder = 0;
        // Try repunit lengths from 1 up to k
        for (int length = 1; length <= k; ++length) {
            remainder = (remainder * 10 + 1) % k;
            if (remainder == 0) {
                return length;
            }
        }
        return -1;
    }
};
