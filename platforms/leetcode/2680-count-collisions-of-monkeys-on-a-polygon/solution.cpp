class Solution {
    public:
    int monkeyMove(int n) {
    const long long modulus = 1000000007;
    long long power = 1;
    long long base = 2;
    long long exponent = n;
    while (exponent > 0) {
    if (exponent % 2 == 1) {
    power = power * base % modulus;
    }
    base = base * base % modulus;
    exponent /= 2;
    }
    return int((power + modulus - 2) % modulus);
    }
    };
