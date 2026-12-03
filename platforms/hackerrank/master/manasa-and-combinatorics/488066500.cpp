#include <bits/stdc++.h>
using namespace std;

const long long MOD = 99991LL;  // prime

long long mod_pow(long long base, long long exp) {
    long long result = 1;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

vector<long long> factorial_, inv_factorial_;

long long small_choose(long long n, long long k) {
    if (k < 0 || k > n) return 0;
    return factorial_[n] * inv_factorial_[k] % MOD * inv_factorial_[n - k] % MOD;
}

// Binomial modulo the prime MOD via Lucas' theorem.
long long lucas_choose(long long n, long long k) {
    if (k < 0 || k > n) return 0;
    long long result = 1;
    while (n > 0 || k > 0) {
        long long ni = n % MOD;
        long long ki = k % MOD;
        if (ki > ni) return 0;
        result = result * small_choose(ni, ki) % MOD;
        n /= MOD;
        k /= MOD;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    factorial_.assign(MOD, 1);
    for (long long i = 1; i < MOD; ++i) factorial_[i] = factorial_[i - 1] * i % MOD;
    inv_factorial_.assign(MOD, 1);
    inv_factorial_[MOD - 1] = mod_pow(factorial_[MOD - 1], MOD - 2);
    for (long long i = MOD - 1; i > 0; --i) inv_factorial_[i - 1] = inv_factorial_[i] * i % MOD;

    int test_cases;
    if (!(cin >> test_cases)) return 0;
    while (test_cases--) {
        long long N;
        cin >> N;
        // Walks from 0 to N in 3N steps staying inside [0, N] (reflection
        // principle across both barriers).
        long long answer = (lucas_choose(3 * N, N) - 2 * lucas_choose(3 * N, N - 1) +
                            lucas_choose(3 * N, N - 2)) % MOD;
        if (answer < 0) answer += MOD;
        cout << answer << '\n';
    }
    return 0;
}
