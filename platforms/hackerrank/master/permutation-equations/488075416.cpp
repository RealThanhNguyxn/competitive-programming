#include <algorithm>
#include <array>
#include <iostream>
#include <map>
#include <vector>

using namespace std;

const long long MOD = 1000000007LL;
const int MAX_J = 59;  // 2^60 > 10^18 >= R

struct TestCase {
    long long n;
    long long l;
    long long r;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) {
        return 0;
    }
    vector<TestCase> tests(t);
    long long max_n = 0;
    for (int i = 0; i < t; ++i) {
        cin >> tests[i].n >> tests[i].l >> tests[i].r;
        max_n = max(max_n, tests[i].n);
    }

    vector<long long> factorial(max_n + 1, 1);
    for (long long i = 1; i <= max_n; ++i) {
        factorial[i] = factorial[i - 1] * i % MOD;
    }
    vector<long long> inverse(max_n + 2, 1);
    for (long long i = 2; i <= max_n + 1; ++i) {
        inverse[i] = MOD - MOD / i * inverse[MOD % i] % MOD;
    }

    // For each needed N, compute c(N-1, j) for j = 0..59, the
    // unsigned Stirling numbers of the first kind. For N >= 2,
    // c(N-1, j) = (N-2)! * e_{j-1}(1, 1/2, ..., 1/(N-2)); the
    // e_k come from Newton identities on harmonic power sums.
    vector<long long> needed;
    for (const TestCase& test : tests) {
        if (test.l <= test.r) {
            needed.push_back(test.n);
        }
    }
    sort(needed.begin(), needed.end());
    needed.erase(unique(needed.begin(), needed.end()), needed.end());

    map<long long, array<long long, MAX_J + 1>> stirling;
    array<long long, MAX_J + 1> power_sum;
    power_sum.fill(0);
    long long current = 0;  // power_sum covers i = 1..current
    for (long long n : needed) {
        array<long long, MAX_J + 1> values;
        values.fill(0);
        if (n == 1) {
            values[0] = 1;  // c(0, 0)
            stirling[n] = values;
            continue;
        }
        while (current < n - 2) {
            ++current;
            long long inv = inverse[current];
            long long power = inv;
            for (int s = 1; s <= MAX_J; ++s) {
                power_sum[s] = (power_sum[s] + power) % MOD;
                power = power * inv % MOD;
            }
        }
        array<long long, MAX_J + 1> elem;
        elem.fill(0);
        elem[0] = 1;
        long long limit = min<long long>(MAX_J - 1, n - 2);
        for (long long j = 1; j <= limit; ++j) {
            long long sum = 0;
            for (long long s = 1; s <= j; ++s) {
                long long term = elem[j - s] * power_sum[s] % MOD;
                sum = (s % 2 == 1) ? (sum + term) % MOD : (sum - term + MOD) % MOD;
            }
            elem[j] = sum * inverse[j] % MOD;
        }
        for (long long j = 1; j <= min<long long>(MAX_J, n - 1); ++j) {
            values[j] = factorial[n - 2] * elem[j - 1] % MOD;
        }
        stirling[n] = values;
    }

    for (const TestCase& test : tests) {
        long long n = test.n;
        long long l = test.l;
        long long r = test.r;
        if (l > r) {
            cout << 0 << '\n';
            continue;
        }
        long long answer = 0;
        if (l == 0) {
            // Permutations with y[1] != 1 have g(y) = 0.
            answer = (answer + factorial[n] - factorial[n - 1] + MOD) % MOD;
        }
        // g(y) = 2^j occurs c(N-1, j) times for j = 0..N-1.
        for (int j = 0; j <= MAX_J && j <= n - 1; ++j) {
            __int128 power = static_cast<__int128>(1) << j;
            if (power >= l && power <= r) {
                answer = (answer + stirling[n][j]) % MOD;
            }
        }
        cout << answer << '\n';
    }
    return 0;
}
