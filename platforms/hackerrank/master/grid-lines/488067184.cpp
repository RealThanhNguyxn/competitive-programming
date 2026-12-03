#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exp) {
    long long result = 1;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

long long gcd_ll(long long a, long long b) {
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

vector<long long> factorial_, inv_factorial_;

long long choose(long long n, long long k) {
    if (k < 0 || k > n || n < 0) return 0;
    return factorial_[n] * inv_factorial_[k] % MOD * inv_factorial_[n - k] % MOD;
}

// Number of collinear K-subsets of the (N+1) x (M+1) lattice points.
long long collinear_subsets(long long N, long long M, long long K) {
    if (N < 0 || M < 0) return 0;
    long long total = 0;
    // Vertical direction (0, 1).
    for (long long s = K - 1; s <= M; ++s) {
        total = (total + (N + 1) % MOD * ((M - s + 1) % MOD) % MOD * choose(s - 1, K - 2)) % MOD;
    }
    // Directions (a, b) with a >= 1, gcd(a, |b|) = 1, span s >= K - 1.
    vector<long long> coprime_count(M + 1), coprime_sum(M + 1);
    for (long long a = 1; a <= N; ++a) {
        coprime_count[0] = 0;
        coprime_sum[0] = 0;
        for (long long b = 1; b <= M; ++b) {
            coprime_count[b] = coprime_count[b - 1];
            coprime_sum[b] = coprime_sum[b - 1];
            if (gcd_ll(a, b) == 1) {
                coprime_count[b]++;
                coprime_sum[b] += b;
            }
        }
        for (long long s = K - 1; s * a <= N; ++s) {
            long long B = M / s;
            long long inner = 0;
            if (a == 1) inner += M + 1;  // b = 0 (horizontal)
            inner += 2 * ((M + 1) * coprime_count[B] - s * coprime_sum[B]);
            long long term = (N - s * a + 1) % MOD * choose(s - 1, K - 2) % MOD;
            term = term * (inner % MOD) % MOD;
            total = (total + term) % MOD;
        }
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    factorial_.assign(3005, 1);
    for (int i = 1; i < 3005; ++i) factorial_[i] = factorial_[i - 1] * i % MOD;
    inv_factorial_.assign(3005, 1);
    inv_factorial_[3004] = mod_pow(factorial_[3004], MOD - 2);
    for (int i = 3004; i > 0; --i) inv_factorial_[i - 1] = inv_factorial_[i] * i % MOD;

    long long N, M, K;
    if (!(cin >> N >> M >> K)) return 0;
    long long answer = collinear_subsets(N, M, K);
    if (N >= 2 && M >= 2) {
        // Subtract subsets lying entirely in the interior.
        answer = (answer - collinear_subsets(N - 2, M - 2, K) + MOD) % MOD;
    }
    cout << answer << '\n';
    return 0;
}
