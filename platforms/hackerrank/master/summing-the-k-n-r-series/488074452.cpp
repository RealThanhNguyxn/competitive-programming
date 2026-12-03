#include <iostream>
#include <vector>

using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exponent) {
    long long result = 1;
    base %= MOD;
    while (exponent > 0) {
        if (exponent & 1LL) {
            result = result * base % MOD;
        }
        base = base * base % MOD;
        exponent >>= 1LL;
    }
    return result;
}

// Sum_{i=1}^{n} i^K r^i (mod MOD), where r = R mod MOD != 1.
long long series_sum(long long k, long long n, long long r) {
    if (r == 0) {
        return 0;
    }
    if (n <= k + 1) {
        long long sum = 0;
        long long r_power = r;
        for (long long i = 1; i <= n; ++i) {
            sum = (sum + mod_pow(i, k) * r_power) % MOD;
            r_power = r_power * r % MOD;
        }
        return sum;
    }

    // S(n) = r^{n+1} P(n) + C with P a degree-K polynomial.
    // First compute S(j) for j = 0..K+1 directly.
    vector<long long> prefix(k + 2, 0);
    long long r_power = r;
    for (long long j = 1; j <= k + 1; ++j) {
        prefix[j] = (prefix[j - 1] + mod_pow(j, k) * r_power) % MOD;
        r_power = r_power * r % MOD;
    }

    long long inv_r = mod_pow(r, MOD - 2);
    vector<long long> inv_r_power(k + 3, 1);
    for (long long j = 1; j <= k + 2; ++j) {
        inv_r_power[j] = inv_r_power[j - 1] * inv_r % MOD;
    }

    vector<long long> factorial(k + 2, 1), inv_factorial(k + 2, 1);
    for (long long i = 1; i <= k + 1; ++i) {
        factorial[i] = factorial[i - 1] * i % MOD;
    }
    inv_factorial[k + 1] = mod_pow(factorial[k + 1], MOD - 2);
    for (long long i = k + 1; i > 0; --i) {
        inv_factorial[i - 1] = inv_factorial[i] * i % MOD;
    }

    // Extrapolating P from points 0..K to K+1 uses weights
    // (-1)^{K-j} C(K+1, j); matching P(K+1) determines C.
    long long sum_a = 0;
    long long sum_a_s = 0;
    for (long long j = 0; j <= k; ++j) {
        long long comb = factorial[k + 1] * inv_factorial[j] % MOD * inv_factorial[k + 1 - j] % MOD;
        long long term = comb * inv_r_power[j + 1] % MOD;
        if ((k - j) % 2) {
            term = (MOD - term) % MOD;
        }
        sum_a = (sum_a + term) % MOD;
        sum_a_s = (sum_a_s + term * prefix[j]) % MOD;
    }
    long long numerator = (sum_a_s - prefix[k + 1] * inv_r_power[k + 2] % MOD + MOD) % MOD;
    long long denominator = (sum_a - inv_r_power[k + 2] + MOD) % MOD;
    long long constant_c = numerator * mod_pow(denominator, MOD - 2) % MOD;

    vector<long long> poly_values(k + 1);
    for (long long j = 0; j <= k; ++j) {
        poly_values[j] = (prefix[j] - constant_c + MOD) % MOD * inv_r_power[j + 1] % MOD;
    }

    long long x = n % MOD;
    long long poly_at_n;
    if (x <= k) {
        poly_at_n = poly_values[x];
    } else {
        vector<long long> pre(k + 1), suf(k + 1);
        for (long long j = 0; j <= k; ++j) {
            pre[j] = (x - j + MOD) % MOD;
            if (j) {
                pre[j] = pre[j] * pre[j - 1] % MOD;
            }
        }
        for (long long j = k; j >= 0; --j) {
            suf[j] = (x - j + MOD) % MOD;
            if (j < k) {
                suf[j] = suf[j] * suf[j + 1] % MOD;
            }
        }
        poly_at_n = 0;
        for (long long j = 0; j <= k; ++j) {
            long long num = 1;
            if (j) {
                num = num * pre[j - 1] % MOD;
            }
            if (j < k) {
                num = num * suf[j + 1] % MOD;
            }
            long long term = poly_values[j] * num % MOD * inv_factorial[j] % MOD *
                             inv_factorial[k - j] % MOD;
            if ((k - j) % 2) {
                poly_at_n = (poly_at_n - term + MOD) % MOD;
            } else {
                poly_at_n = (poly_at_n + term) % MOD;
            }
        }
    }
    return (mod_pow(r, n + 1) * poly_at_n + constant_c) % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_cases;
    if (!(cin >> test_cases)) {
        return 0;
    }
    while (test_cases--) {
        long long k, n, r;
        cin >> k >> n >> r;
        cout << series_sum(k, n, r % MOD) << '\n';
    }
    return 0;
}
