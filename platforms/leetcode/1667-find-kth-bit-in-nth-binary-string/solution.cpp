class Solution {
public:
    char findKthBit(int n, int k) {
        // Base case
        if (n == 1) return '0';

        int mid = 1 << (n - 1); // 2^(n-1)
        
        // If k is the middle, it's always '1'
        if (k == mid) return '1';

        if (k < mid) {
            // In the left half
            return findKthBit(n - 1, k);
        } else {
            // In the right half: find the mirrored position
            int mirror = (mid << 1) - k;
            char bit = findKthBit(n - 1, mirror);
            // Invert
            return bit == '0' ? '1' : '0';
        }
    }
};
