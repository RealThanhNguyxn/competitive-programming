#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const int MAX_N = 1000005;

long long mod_pow(long long base, long long exp) {
    long long result = 1;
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

    vector<long long> factorial(MAX_N), inv_factorial(MAX_N);
    factorial[0] = 1;
    for (int i = 1; i < MAX_N; ++i) factorial[i] = factorial[i - 1] * i % MOD;
    inv_factorial[MAX_N - 1] = mod_pow(factorial[MAX_N - 1], MOD - 2);
    for (int i = MAX_N - 1; i > 0; --i) inv_factorial[i - 1] = inv_factorial[i] * i % MOD;

    auto choose = [&](long long n, long long k) -> long long {
        if (k < 0 || k > n || n < 0) return 0;
        return factorial[n] * inv_factorial[k] % MOD * inv_factorial[n - k] % MOD;
    };

    int q;
    if (!(cin >> q)) return 0;
    while (q--) {
        long long n, k;
        cin >> n >> k;
        long long answer = 0;
        if (k >= 2) {
            // Sum over the number r of runs: run lengths are compositions of k
            // into r parts >= 2, and the r runs fit into [1..n] with gaps.
            long long max_runs = min(k / 2, n - k + 1);
            for (long long r = 1; r <= max_runs; ++r) {
                answer = (answer + choose(k - r - 1, r - 1) * choose(n - k + 1, r)) % MOD;
            }
        }
        cout << answer << '\n';
    }
    return 0;
}
