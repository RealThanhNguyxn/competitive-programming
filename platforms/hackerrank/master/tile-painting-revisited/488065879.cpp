#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const long long INV2 = 500000004LL;

long long mod_mul(long long a, long long b) {
    return (long long)((__int128)(a % MOD) * (b % MOD) % MOD);
}

// Sum of d over [l, r], modulo MOD.
long long range_sum_mod(long long l, long long r) {
    return mod_mul(mod_mul(l + r, r - l + 1), INV2);
}

// q * (q + 1) / 2 modulo MOD.
long long triangular_mod(long long q) {
    return mod_mul(mod_mul(q, q + 1), INV2);
}

long long solve_one(long long N) {
    long long x = N - 1;
    long long sum_tau = 0;    // sum_{t<=x} tau(t) = sum_d floor(x / d)
    long long sum_t_tau = 0;  // sum_{t<=x} t*tau(t) = sum_d d * T(floor(x / d))
    long long l = 1;
    while (l <= x) {
        long long q = x / l;
        long long r = x / q;
        sum_tau = (sum_tau + mod_mul(q, r - l + 1)) % MOD;
        sum_t_tau = (sum_t_tau + mod_mul(triangular_mod(q), range_sum_mod(l, r))) % MOD;
        l = r + 1;
    }
    // Answer = N (singletons) + sum_{t=1}^{N-1} (N - t) * tau(t).
    long long answer = (N % MOD + mod_mul(N, sum_tau) - sum_t_tau) % MOD;
    if (answer < 0) answer += MOD;
    return answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_cases;
    if (!(cin >> test_cases)) return 0;
    while (test_cases--) {
        long long N;
        cin >> N;
        cout << solve_one(N) << '\n';
    }
    return 0;
}
