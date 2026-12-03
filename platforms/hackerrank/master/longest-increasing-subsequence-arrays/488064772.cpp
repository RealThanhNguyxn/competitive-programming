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

    int p;
    if (!(cin >> p)) return 0;
    vector<pair<long long, long long>> queries(p);
    long long max_m = 0;
    for (int i = 0; i < p; ++i) {
        cin >> queries[i].first >> queries[i].second;
        max_m = max(max_m, queries[i].first);
    }

    // Modular inverses of 1..max_m for the term recurrences.
    vector<long long> inv(max_m + 2, 1);
    for (long long i = 2; i <= max_m + 1; ++i) {
        inv[i] = MOD - MOD / i * inv[MOD % i] % MOD;
    }

    for (const auto &query : queries) {
        long long m = query.first;
        long long n = query.second;
        if (n == 1) {
            cout << 1 << '\n';
            continue;
        }
        // Answer = sum_{s=n}^{m} C(m, s) (n-1)^{m-s}; use the shorter side.
        long long answer;
        if (n <= m - n + 1) {
            // Complement: n^m - sum_{s=0}^{n-1} C(m, s) (n-1)^{m-s}.
            long long inv_nm1 = mod_pow(n - 1, MOD - 2);
            long long term = mod_pow(n - 1, m);  // s = 0
            long long sum = 0;
            for (long long s = 0; s < n; ++s) {
                sum = (sum + term) % MOD;
                term = term * ((m - s) % MOD) % MOD * inv[s + 1] % MOD * inv_nm1 % MOD;
            }
            answer = (mod_pow(n, m) - sum + MOD) % MOD;
        } else {
            // Direct sum from s = n to m, starting from s = m term (= 1).
            long long term = 1;  // s = m: C(m, m) (n-1)^0
            long long sum = 0;
            for (long long s = m; s >= n; --s) {
                sum = (sum + term) % MOD;
                // term_{s-1} = term_s * s / (m - s + 1) * (n - 1)
                term = term * (s % MOD) % MOD * inv[m - s + 1] % MOD * ((n - 1) % MOD) % MOD;
            }
            answer = sum;
        }
        cout << answer << '\n';
    }
    return 0;
}
