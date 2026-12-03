#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N, L;
    if (!(cin >> N >> L)) return 0;
    long long k = N - L;  // number of internal (non-leaf) nodes
    long long n = N - 2;  // Prufer sequence length

    vector<long long> factorial(N + 1), inv_factorial(N + 1);
    factorial[0] = 1;
    for (long long i = 1; i <= N; ++i) factorial[i] = factorial[i - 1] * i % MOD;
    inv_factorial[N] = mod_pow(factorial[N], MOD - 2);
    for (long long i = N; i > 0; --i) inv_factorial[i - 1] = inv_factorial[i] * i % MOD;

    auto choose = [&](long long nn, long long kk) -> long long {
        if (kk < 0 || kk > nn) return 0;
        return factorial[nn] * inv_factorial[kk] % MOD * inv_factorial[nn - kk] % MOD;
    };

    // k! * S(n, k) = sum_{j=0}^{k} (-1)^{k-j} C(k, j) j^n (surjections).
    long long surjections = 0;
    for (long long j = 0; j <= k; ++j) {
        long long term = choose(k, j) * mod_pow(j, n) % MOD;
        if ((k - j) % 2 == 1) {
            surjections = (surjections - term + MOD) % MOD;
        } else {
            surjections = (surjections + term) % MOD;
        }
    }

    // Choose the leaf set, then a surjection onto the internal nodes.
    long long answer = choose(N, k) * surjections % MOD;
    cout << answer << '\n';
    return 0;
}
