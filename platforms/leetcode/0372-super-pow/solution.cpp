class Solution {
public:
    int superPow(int a, vector<int>& b) {
        const int mod = 1337;
        a %= mod;
        int result = 1;
        for (int digit : b) {
            result = modPow(result, 10, mod) * modPow(a, digit, mod) % mod;
        }
        return result;
    }

private:
    int modPow(int base, int exponent, int mod) {
        int result = 1;
        base %= mod;
        while (exponent > 0) {
            if (exponent & 1) {
                result = result * base % mod;
            }
            base = base * base % mod;
            exponent >>= 1;
        }
        return result;
    }
};
