#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const int MAX_N = 1000;
const int DIGITS = 10;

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

    int test_cases;
    if (!(cin >> test_cases)) return 0;
    vector<pair<int, int>> queries(test_cases);
    int max_n = 0;
    int max_k = 0;
    for (int i = 0; i < test_cases; ++i) {
        long long n, k;
        cin >> n >> k;
        int capped_k = (int)min<long long>(k, MAX_N);
        queries[i] = make_pair((int)n, capped_k);
        max_n = max(max_n, (int)n);
        max_k = max(max_k, capped_k);
    }

    vector<long long> factorial(MAX_N + 1), inv_factorial(MAX_N + 1);
    factorial[0] = 1;
    for (int i = 1; i <= MAX_N; ++i) factorial[i] = factorial[i - 1] * i % MOD;
    inv_factorial[MAX_N] = mod_pow(factorial[MAX_N], MOD - 2);
    for (int i = MAX_N; i > 0; --i) inv_factorial[i - 1] = inv_factorial[i] * i % MOD;

    vector<vector<long long>> binom(DIGITS + 1, vector<long long>(DIGITS + 1, 0));
    for (int d = 0; d <= DIGITS; ++d) {
        binom[d][0] = binom[d][d] = 1;
        for (int j = 1; j < d; ++j) binom[d][j] = (binom[d - 1][j - 1] + binom[d - 1][j]) % MOD;
    }

    // powers[d][i] = coefficient of x^i in P_k(x)^d, P_k = sum_{j<=k} x^j / j!
    vector<vector<long long>> powers(DIGITS + 1, vector<long long>(max_n + 1, 0));
    for (int d = 0; d <= DIGITS; ++d) powers[d][0] = 1;  // k = 0: P_0 = 1

    vector<vector<long long>> answer(max_n + 1, vector<long long>(max_k + 1, 0));
    long long inv_ten = mod_pow(10, MOD - 2);

    for (int k = 1; k <= max_k; ++k) {
        // P_k = P_{k-1} + x^k / k!, expand each power with the binomial theorem.
        vector<vector<long long>> next_powers(DIGITS + 1, vector<long long>(max_n + 1, 0));
        vector<long long> inv_fact_pow(DIGITS + 1, 1);
        for (int j = 1; j <= DIGITS; ++j) inv_fact_pow[j] = inv_fact_pow[j - 1] * inv_factorial[k] % MOD;
        for (int d = 0; d <= DIGITS; ++d) {
            for (int j = 0; j <= d; ++j) {
                int shift = j * k;
                if (shift > max_n) break;
                long long scale = binom[d][j] * inv_fact_pow[j] % MOD;
                for (int i = 0; i + shift <= max_n; ++i) {
                    if (powers[d - j][i] == 0) continue;
                    next_powers[d][i + shift] =
                        (next_powers[d][i + shift] + scale * powers[d - j][i]) % MOD;
                }
            }
        }
        powers = next_powers;
        for (int n = 1; n <= max_n; ++n) {
            long long total_strings = factorial[n] * powers[DIGITS][n] % MOD;
            // By digit symmetry, 9/10 of all strings have a nonzero first digit.
            answer[n][k] = total_strings * 9 % MOD * inv_ten % MOD;
        }
    }

    for (const auto &query : queries) {
        cout << answer[query.first][query.second] << '\n';
    }
    return 0;
}
