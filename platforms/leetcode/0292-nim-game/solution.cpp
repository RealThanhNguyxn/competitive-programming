class Solution {
public:
    bool canWinNim(int n) {
        // If n is divisible by 4, the first player loses
        return n % 4 != 0;
    }
};
