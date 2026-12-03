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

    int test_count;
    if (!(cin >> test_count)) return 0;
    vector<pair<int, int>> queries(test_count);
    int max_n = 0;
    for (int i = 0; i < test_count; ++i) {
        cin >> queries[i].first >> queries[i].second;
        max_n = max(max_n, queries[i].first);
    }

    vector<long long> factorial(max_n + 1), inv_factorial(max_n + 1), derangements(max_n + 1);
    factorial[0] = 1;
    for (int i = 1; i <= max_n; ++i) factorial[i] = factorial[i - 1] * i % MOD;
    inv_factorial[max_n] = mod_pow(factorial[max_n], MOD - 2);
    for (int i = max_n; i > 0; --i) inv_factorial[i - 1] = inv_factorial[i] * i % MOD;

    derangements[0] = 1;
    if (max_n >= 1) derangements[1] = 0;
    for (int i = 2; i <= max_n; ++i) {
        derangements[i] = (i - 1) * (derangements[i - 1] + derangements[i - 2]) % MOD;
    }

    for (size_t qi = 0; qi < queries.size(); ++qi) {
        int n = queries[qi].first;
        int k = queries[qi].second;
        if (k == 1) {
            cout << 0 << '\n';
            continue;
        }
        // Inclusion-exclusion over m distinguished disjoint k-cycles:
        // sum_{m>=1} (-1)^{m+1} n! / ((n-mk)! m! k^m) * D_{n-mk}.
        long long answer = 0;
        long long inv_k_pow = 1;
        long long inv_k = mod_pow(k, MOD - 2);
        for (int m = 1; m * k <= n; ++m) {
            inv_k_pow = inv_k_pow * inv_k % MOD;
            int rest = n - m * k;
            long long term = factorial[n] * inv_factorial[rest] % MOD;
            term = term * inv_factorial[m] % MOD * inv_k_pow % MOD;
            term = term * derangements[rest] % MOD;
            if (m % 2 == 1) {
                answer = (answer + term) % MOD;
            } else {
                answer = (answer - term + MOD) % MOD;
            }
        }
        cout << answer << '\n';
    }
    return 0;
}
