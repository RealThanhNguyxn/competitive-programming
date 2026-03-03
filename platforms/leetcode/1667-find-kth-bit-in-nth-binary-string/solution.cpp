class Solution {
public:
    char findKthBit(int n, int k) {
        bool inv = false;
        unsigned pow2 = 1u << n;          // 2^n

        while (n > 1) {
            unsigned mid = pow2 >> 1;     // 2^(n-1)

            if ((unsigned)k == mid) return inv ? '0' : '1';

            if ((unsigned)k > mid) {
                inv = !inv;              // right half => invert
                k = (int)(pow2 - (unsigned)k); // mirror position
            }

            pow2 >>= 1;
            --n;
        }

        return inv ? '1' : '0';           // S1 = "0"
    }
};
