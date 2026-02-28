class Solution {
public:
    int concatenatedBinary(int n) {
        static constexpr unsigned MOD = 1000000007u;
        unsigned res = 0;
        int bitLen = 0, nextPow = 1;

        for (unsigned i = 1; i <= (unsigned)n; ++i) {
            if ((int)i == nextPow) { ++bitLen; nextPow <<= 1; }
            unsigned long long x = ((unsigned long long)res << bitLen) | i;
            res = (unsigned)(x % MOD);
        }
        return (int)res;
    }
};
