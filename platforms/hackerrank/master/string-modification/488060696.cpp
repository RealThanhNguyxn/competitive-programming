#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000003LL;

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

    long long n, k;
    if (!(cin >> n >> k)) return 0;
    string s;
    cin >> s;

    vector<int> count(26, 0);
    for (char ch : s) {
        if ('A' <= ch && ch <= 'Z') count[ch - 'A']++;
    }
    int total_letters = (int)s.size();

    // Factorials modulo the prime MOD, for Lucas binomials C(r, x), r < MOD.
    vector<long long> factorial(MOD), inv_factorial(MOD);
    factorial[0] = 1;
    for (long long i = 1; i < MOD; ++i) {
        factorial[i] = factorial[i - 1] * i % MOD;
    }
    inv_factorial[MOD - 1] = mod_pow(factorial[MOD - 1], MOD - 2);
    for (long long i = MOD - 1; i > 0; --i) {
        inv_factorial[i - 1] = inv_factorial[i] * i % MOD;
    }

    auto choose_small = [&](long long r, long long x) -> long long {
        if (x < 0 || x > r) return 0;
        return factorial[r] * inv_factorial[x] % MOD * inv_factorial[r - x] % MOD;
    };

    // Inserting x copies of the current letter into a string of length
    // L = n - d made of higher symbols: choose their gaps so that at
    // least k higher symbols lie between consecutive copies.
    // The number of choices is C(L + k - x * (k - 1), x).
    auto insert_ways = [&](long long d, long long x) -> long long {
        if (x == 0) return 1;
        long long top = n - d + k - x * (k - 1);
        if (top < x) return 0;
        long long r = top % MOD;  // Lucas theorem, since x < MOD.
        if (r < x) return 0;
        return choose_small(r, x);
    };

    // dp[d]: ways after inserting some higher letters, with d letters
    // still to place. Initially d underscores-free slots are chosen by
    // fixing the number of letters that will be used.
    vector<long long> dp(total_letters + 1, 0), next_dp(total_letters + 1, 0);
    long long max_used = min<long long>(total_letters, n);
    for (long long d = 0; d <= max_used; ++d) dp[d] = 1;

    for (int letter = 25; letter >= 0; --letter) {
        int available = count[letter];
        if (available == 0) continue;
        fill(next_dp.begin(), next_dp.end(), 0);
        for (int d = 0; d <= total_letters; ++d) {
            if (dp[d] == 0) continue;
            int x_max = min(available, d);
            for (int x = 0; x <= x_max; ++x) {
                long long ways = insert_ways(d, x);
                if (ways != 0) {
                    next_dp[d - x] = (next_dp[d - x] + dp[d] * ways) % MOD;
                }
            }
        }
        dp.swap(next_dp);
    }

    cout << dp[0] % MOD << '\n';
    return 0;
}
