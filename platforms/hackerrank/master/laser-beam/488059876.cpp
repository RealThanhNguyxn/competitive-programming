#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const long long INV6 = 166666668LL;

long long square_sum(long long x) {
    long long a = x % MOD;
    long long b = (x + 1) % MOD;
    long long c = (2 * (x % MOD) + 1) % MOD;
    return a * b % MOD * c % MOD * INV6 % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_count;
    if (!(cin >> test_count)) {
        return 0;
    }
    struct TestCase {
        long long n;
        long long m;
        long long d;
    };
    vector<TestCase> tests(test_count);
    long long max_n = 0;
    for (int i = 0; i < test_count; ++i) {
        cin >> tests[i].n >> tests[i].m >> tests[i].d;
        max_n = max(max_n, tests[i].n);
    }

    long long sieve_limit = min<long long>(max_n, 2100000LL);
    vector<int> smallest_prime(sieve_limit + 1, 0);
    vector<int> primes;
    for (long long i = 2; i <= sieve_limit; ++i) {
        if (smallest_prime[i] == 0) {
            smallest_prime[i] = static_cast<int>(i);
            primes.push_back(static_cast<int>(i));
        }
        for (int prime : primes) {
            long long value = i * prime;
            if (value > sieve_limit) {
                break;
            }
            smallest_prime[value] = prime;
            if (prime == smallest_prime[i]) {
                break;
            }
        }
    }

    // Prefix sums of the Jordan totient J_2(i) = i^2 * product_{p|i} (1 - p^-2).
    vector<int> jordan_prefix(sieve_limit + 1, 0);
    vector<int> jordan(sieve_limit + 1, 0);
    if (sieve_limit >= 1) {
        jordan[1] = 1;
    }
    for (long long i = 2; i <= sieve_limit; ++i) {
        int prime = smallest_prime[i];
        long long rest = i / prime;
        long long prime_sq = 1LL * prime * prime % MOD;
        if (rest % prime == 0) {
            jordan[i] = static_cast<int>(jordan[rest] * prime_sq % MOD);
        } else {
            jordan[i] = static_cast<int>(jordan[rest] * (prime_sq - 1 + MOD) % MOD);
        }
    }
    long long running = 0;
    for (long long i = 1; i <= sieve_limit; ++i) {
        running += jordan[i];
        if (running >= MOD) {
            running -= MOD;
        }
        jordan_prefix[i] = static_cast<int>(running);
    }

    for (const TestCase& test : tests) {
        long long n = test.n;
        long long limit = min(n, sieve_limit);

        vector<long long> values;
        for (long long left = 1; left <= n;) {
            long long quotient = n / left;
            long long right = n / quotient;
            values.push_back(right);
            left = right + 1;
        }
        unordered_map<long long, int> value_index;
        value_index.reserve(values.size() * 2);
        for (int i = 0; i < static_cast<int>(values.size()); ++i) {
            value_index[values[i]] = i;
        }

        // Du Jiao sieve for S(x) = sum_{i<=x} J_2(i).
        vector<int> summatory(values.size(), 0);
        for (int vi = 0; vi < static_cast<int>(values.size()); ++vi) {
            long long x = values[vi];
            if (x <= limit) {
                summatory[vi] = jordan_prefix[x];
                continue;
            }
            long long current = square_sum(x);
            for (long long left = 2; left <= x;) {
                long long quotient = x / left;
                long long right = x / quotient;
                long long coeff = (right - left + 1) % MOD;
                int quotient_index = value_index[quotient];
                current = (current - coeff * summatory[quotient_index]) % MOD;
                left = right + 1;
            }
            current %= MOD;
            if (current < 0) {
                current += MOD;
            }
            summatory[vi] = static_cast<int>(current);
        }

        long long max_s = n / test.m;
        long long answer = 0;
        int previous_index = -1;
        for (long long left = 1; left <= max_s;) {
            long long t = n / left;
            long long right = n / t;
            if (right > max_s) {
                right = max_s;
            }
            int right_index = value_index[right];
            if (t >= test.m && t % test.d == 0) {
                long long interval_sum = summatory[right_index];
                if (previous_index >= 0) {
                    interval_sum -= summatory[previous_index];
                }
                answer = (answer + 24 * (interval_sum % MOD)) % MOD;
            }
            previous_index = right_index;
            left = right + 1;
        }
        if (n >= test.m && n % test.d == 0) {
            answer += 2;
        }
        answer %= MOD;
        if (answer < 0) {
            answer += MOD;
        }
        cout << answer << '\n';
    }
    return 0;
}
