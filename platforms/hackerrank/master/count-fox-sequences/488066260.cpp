#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const int MAX_N = 200005;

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

    int test_cases;
    if (!(cin >> test_cases)) return 0;
    while (test_cases--) {
        long long n, lo, hi;
        cin >> n >> lo >> hi;
        long long m = hi - lo + 1;  // number of distinct values
        if (m == 1) {
            cout << 1 << '\n';
            continue;
        }
        long long parts = m - 1;
        // For max frequency k = j + 1 attained by one chosen value, the other
        // parts are compositions of n - 1 - j into `parts` parts each <= j.
        long long total = 0;
        for (long long j = 0; j <= n - 1; ++j) {
            long long s = n - 1 - j;
            long long ways = 0;
            for (long long t = 0; t <= parts && t * (j + 1) <= s; ++t) {
                long long term = choose(parts, t) * choose(s - t * (j + 1) + parts - 1, parts - 1) % MOD;
                if (t % 2 == 0) ways = (ways + term) % MOD;
                else ways = (ways - term + MOD) % MOD;
            }
            total = (total + ways) % MOD;
        }
        cout << total * (m % MOD) % MOD << '\n';
    }
    return 0;
}
