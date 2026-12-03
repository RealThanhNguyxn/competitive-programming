#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1LL) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1LL;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m, k;
    if (!(cin >> n >> m >> k)) return 0;
    // The road graph is regular, so every city has degree d = 2k / m.
    // Consecutive itinerary cities form a highway with probability p = d / m,
    // independently across positions, so we need the expected longest run
    // of successes in N = n - 1 Bernoulli(p) trials.
    long long d = (2 * k) / m;
    long long p = (d % MOD) * mod_pow(m % MOD, MOD - 2) % MOD;
    long long q = (1 - p + MOD) % MOD;
    long long N = n - 1;
    if (N <= 0 || p == 0) {
        cout << 1 << '\n';
        return 0;
    }

    vector<long long> fact(N + 1), inv_fact(N + 1);
    fact[0] = 1;
    for (long long i = 1; i <= N; ++i) fact[i] = fact[i - 1] * i % MOD;
    inv_fact[N] = mod_pow(fact[N], MOD - 2);
    for (long long i = N; i > 0; --i) inv_fact[i - 1] = inv_fact[i] * i % MOD;
    auto binom = [&](long long nn, long long kk) -> long long {
        if (kk < 0 || kk > nn || nn < 0) return 0;
        return fact[nn] * inv_fact[kk] % MOD * inv_fact[nn - kk] % MOD;
    };

    vector<long long> pow_p(N + 1), pow_q(N + 1);
    pow_p[0] = 1;
    pow_q[0] = 1;
    for (long long i = 1; i <= N; ++i) {
        pow_p[i] = pow_p[i - 1] * p % MOD;
        pow_q[i] = pow_q[i - 1] * q % MOD;
    }

    long long expected_run = 0;
    for (long long c = 1; c <= N; ++c) {
        expected_run = (expected_run + pow_p[c]) % MOD;
    }
    for (long long u = 1; u <= N; ++u) {
        long long sign = (u % 2 == 1) ? 1 : MOD - 1;
        for (long long v = u; v <= N; v += u) {
            long long term = binom(N - v, u) * pow_q[u] % MOD;
            if (u >= 2) {
                term = (term + binom(N - v, u - 1) * pow_q[u - 1]) % MOD;
            }
            expected_run = (expected_run + sign * pow_p[v] % MOD * term) % MOD;
        }
    }
    long long answer = (1 + expected_run) % MOD;
    cout << answer << '\n';
    return 0;
}
