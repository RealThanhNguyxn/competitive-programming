class Solution {
public:
    int kthFactor(int n, int k) {
        // Check all numbers from 1 up to n
        for (int i = 1; i <= n; ++i) {
            if (n % i == 0) {  // i is a factor of n
                --k;
                if (k == 0)   // we've found the kth factor
                    return i;
            }
        }
        return -1;  // fewer than k factors exist
    }
};
