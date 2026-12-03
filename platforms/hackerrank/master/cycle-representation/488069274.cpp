#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    if (base < 0) base += MOD;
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

    int T;
    if (!(cin >> T)) return 0;
    vector<pair<int, vector<int>>> tests(T);
    int max_n = 0;
    for (int t = 0; t < T; ++t) {
        int n, m;
        cin >> n >> m;
        tests[t].first = n;
        tests[t].second.resize(m);
        for (int i = 0; i < m; ++i) cin >> tests[t].second[i];
        max_n = max(max_n, n);
    }

    vector<long long> fact(max_n + 1), inv_fact(max_n + 1);
    fact[0] = 1;
    for (int i = 1; i <= max_n; ++i) fact[i] = fact[i - 1] * i % MOD;
    inv_fact[max_n] = mod_pow(fact[max_n], MOD - 2);
    for (int i = max_n; i > 0; --i) inv_fact[i - 1] = inv_fact[i] * i % MOD;

    auto binom = [&](int N, int K) -> long long {
        if (K < 0 || K > N || N < 0) return 0;
        return fact[N] * inv_fact[K] % MOD * inv_fact[N - K] % MOD;
    };

    for (int t = 0; t < T; ++t) {
        int n = tests[t].first;
        const vector<int>& lengths = tests[t].second;
        int m = (int)lengths.size();
        if (m == 0) {
            cout << 0 << '\n';
            continue;
        }
        vector<long long> cnt(n + 1, 0);
        for (int l : lengths) cnt[l]++;

        // Count tuples whose product is a fixed n-cycle via hook characters,
        // then multiply by the number (n-1)! of n-cycles.
        long long prefactor = fact[n - 1];
        prefactor = prefactor * mod_pow(fact[n], m - 1) % MOD;
        for (int l = 2; l <= n; ++l) {
            if (cnt[l] == 0) continue;
            long long denom = (long long)l * fact[n - l] % MOD;
            prefactor = prefactor * mod_pow(mod_pow(denom, MOD - 2), cnt[l]) % MOD;
        }

        long long sum = 0;
        for (int k = 0; k <= n - 1; ++k) {
            long long prod = 1;
            for (int l = 2; l <= n; ++l) {
                if (cnt[l] == 0) continue;
                long long chi;
                if (l == n) {
                    chi = (k % 2 == 0) ? 1 : MOD - 1;
                } else {
                    chi = binom(n - l - 1, k);
                    long long second = binom(n - l - 1, k - l);
                    if ((l - 1) % 2 == 1) second = (MOD - second) % MOD;
                    chi = (chi + second) % MOD;
                }
                prod = prod * mod_pow(chi, cnt[l]) % MOD;
                if (prod == 0) break;
            }
            if (prod == 0) continue;
            long long dim = binom(n - 1, k);
            long long term = prod * mod_pow(mod_pow(dim, MOD - 2), m - 1) % MOD;
            if (k % 2 == 1) sum = (sum - term + MOD) % MOD;
            else sum = (sum + term) % MOD;
        }
        long long answer = prefactor * sum % MOD;
        cout << answer << '\n';
    }
    return 0;
}
