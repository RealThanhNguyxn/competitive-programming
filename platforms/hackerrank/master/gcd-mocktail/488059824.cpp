#include <bits/stdc++.h>
using namespace std;

const long long MOD = 30000001LL;

long long mod_pow(long long base, long long exponent) {
    long long result = 1;
    base %= MOD;
    while (exponent > 0) {
        if (exponent & 1LL) {
            result = result * base % MOD;
        }
        base = base * base % MOD;
        exponent >>= 1LL;
    }
    return result;
}

long long mod_inverse_small(long long value) {
    long long old_r = value;
    long long r = MOD;
    long long old_s = 1;
    long long s = 0;
    while (r != 0) {
        long long quotient = old_r / r;
        long long next_r = old_r - quotient * r;
        old_r = r;
        r = next_r;
        long long next_s = old_s - quotient * s;
        old_s = s;
        s = next_s;
    }
    long long inverse = old_s % MOD;
    if (inverse < 0) {
        inverse += MOD;
    }
    return inverse;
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
        long long d;
        vector<int> queries;
    };
    vector<TestCase> tests;
    long long max_n = 0;
    int max_l = 0;
    for (int tc = 0; tc < test_count; ++tc) {
        TestCase test;
        int query_count;
        cin >> test.n >> test.d >> query_count;
        test.queries.resize(query_count);
        for (int i = 0; i < query_count; ++i) {
            cin >> test.queries[i];
            max_l = max(max_l, test.queries[i]);
        }
        max_n = max(max_n, test.n);
        tests.push_back(std::move(test));
    }

    // Stirling numbers of the second kind, for power sums P_L(x) = sum_{i=1}^x i^L.
    vector<vector<long long>> stirling(max_l + 1, vector<long long>(max_l + 1, 0));
    stirling[0][0] = 1;
    for (int n = 1; n <= max_l; ++n) {
        for (int k = 1; k <= n; ++k) {
            stirling[n][k] = (k * stirling[n - 1][k] + stirling[n - 1][k - 1]) % MOD;
        }
    }
    vector<long long> inv_small(max_l + 2, 1);
    for (int i = 1; i <= max_l + 1; ++i) {
        inv_small[i] = mod_inverse_small(i);
    }

    const long long sieve_limit = min<long long>(max_n, 200000LL);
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
    if (sieve_limit >= 1) {
        smallest_prime[1] = 1;
    }

    auto power_sum = [&](long long x, int power) -> long long {
        if (x <= 0) {
            return 0;
        }
        vector<long long> falling(power + 1, 0);
        falling[0] = (x + 1) % MOD;
        for (int k = 1; k <= power; ++k) {
            falling[k] = falling[k - 1] * ((x - k + 1) % MOD) % MOD;
        }
        long long result = 0;
        for (int k = 0; k <= power; ++k) {
            result = (result + stirling[power][k] * falling[k] % MOD * inv_small[k + 1]) % MOD;
        }
        if (power == 0) {
            result = (result - 1 + MOD) % MOD;
        }
        return result;
    };

    for (const TestCase& test : tests) {
        long long n = test.n;
        vector<int> distinct_l = test.queries;
        sort(distinct_l.begin(), distinct_l.end());
        distinct_l.erase(unique(distinct_l.begin(), distinct_l.end()), distinct_l.end());
        int l_count = static_cast<int>(distinct_l.size());
        unordered_map<int, int> l_index;
        for (int i = 0; i < l_count; ++i) {
            l_index[distinct_l[i]] = i;
        }

        long long limit = min(n, sieve_limit);
        vector<vector<int>> prefix(l_count, vector<int>(limit + 1, 0));
        vector<int> jordan(limit + 1, 0);
        vector<int> prime_power(limit + 1, 0);
        for (int li = 0; li < l_count; ++li) {
            int power = distinct_l[li];
            for (int prime : primes) {
                if (prime > limit) {
                    break;
                }
                prime_power[prime] = static_cast<int>(mod_pow(prime, power));
            }
            if (limit >= 1) {
                jordan[1] = 1;
            }
            for (long long i = 2; i <= limit; ++i) {
                int prime = smallest_prime[i];
                long long rest = i / prime;
                if (rest % prime == 0) {
                    jordan[i] = static_cast<int>(jordan[rest] * 1LL * prime_power[prime] % MOD);
                } else {
                    long long factor = (prime_power[prime] - 1 + MOD) % MOD;
                    jordan[i] = static_cast<int>(jordan[rest] * factor % MOD);
                }
            }
            long long running = 0;
            for (long long i = 1; i <= limit; ++i) {
                running += jordan[i];
                if (running >= MOD) {
                    running -= MOD;
                }
                prefix[li][i] = static_cast<int>(running);
            }
        }

        // Distinct values of floor(n / t), in increasing order.
        vector<long long> values;
        for (long long left = 1; left <= n;) {
            long long quotient = n / left;
            long long right = n / quotient;
            values.push_back(right);
            left = right + 1;
        }
        unordered_map<long long, int> value_index;
        for (int i = 0; i < static_cast<int>(values.size()); ++i) {
            value_index[values[i]] = i;
        }

        // Du Jiao sieve: S_L(x) = P_L(x) - sum_{k>=2} S_L(x / k), grouped by quotient.
        vector<vector<int>> summatory(l_count, vector<int>(values.size(), 0));
        for (int vi = 0; vi < static_cast<int>(values.size()); ++vi) {
            long long x = values[vi];
            if (x <= limit) {
                for (int li = 0; li < l_count; ++li) {
                    summatory[li][vi] = prefix[li][x];
                }
                continue;
            }
            vector<long long> current(l_count, 0);
            for (int li = 0; li < l_count; ++li) {
                current[li] = power_sum(x, distinct_l[li]);
            }
            for (long long left = 2; left <= x;) {
                long long quotient = x / left;
                long long right = x / quotient;
                long long coeff = (right - left + 1) % MOD;
                int quotient_index = value_index[quotient];
                for (int li = 0; li < l_count; ++li) {
                    current[li] = (current[li] - coeff * summatory[li][quotient_index]) % MOD;
                }
                left = right + 1;
            }
            for (int li = 0; li < l_count; ++li) {
                long long value = current[li] % MOD;
                if (value < 0) {
                    value += MOD;
                }
                summatory[li][vi] = static_cast<int>(value);
            }
        }

        vector<long long> answers(l_count, 0);
        int previous_index = -1;
        for (long long left = 1; left <= n;) {
            long long quotient = n / left;
            long long right = n / quotient;
            int right_index = value_index[right];
            long long quotient_power = mod_pow(quotient, test.d);
            for (int li = 0; li < l_count; ++li) {
                long long interval_sum = summatory[li][right_index];
                if (previous_index >= 0) {
                    interval_sum -= summatory[li][previous_index];
                }
                answers[li] = (answers[li] + quotient_power * (interval_sum % MOD)) % MOD;
            }
            previous_index = right_index;
            left = right + 1;
        }
        for (int query : test.queries) {
            long long answer = answers[l_index[query]] % MOD;
            if (answer < 0) {
                answer += MOD;
            }
            cout << answer << '\n';
        }
    }
    return 0;
}
