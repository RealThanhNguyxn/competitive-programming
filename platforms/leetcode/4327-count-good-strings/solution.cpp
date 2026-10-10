
class Solution {
    static constexpr long long MOD = 1000000007LL;

    // Returns {F(n), F(n + 1)}
    pair<long long, long long> fib(long long n) {
        if (n == 0) {
            return {0, 1};
        }

        auto [a, b] = fib(n / 2);

        long long c = a * ((2 * b % MOD - a + MOD) % MOD) % MOD;
        long long d = (a * a % MOD + b * b % MOD) % MOD;

        if (n % 2 == 0) {
            return {c, d};
        }

        return {d, (c + d) % MOD};
    }

public:
    int countGoodStrings(long long n) {
        return static_cast<int>(2LL * fib(n).first % MOD);
    }
};

