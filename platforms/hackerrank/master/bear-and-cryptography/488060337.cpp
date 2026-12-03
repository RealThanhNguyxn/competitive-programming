#include <bits/stdc++.h>
using namespace std;

typedef long long int64;
typedef __int128 i128;

int64 mul_mod(int64 a, int64 b, int64 mod) {
    return (int64)((i128)a * b % mod);
}

int64 pow_mod(int64 base, int64 exponent, int64 mod) {
    int64 result = 1 % mod;
    base %= mod;
    while (exponent > 0) {
        if (exponent & 1LL) {
            result = mul_mod(result, base, mod);
        }
        base = mul_mod(base, base, mod);
        exponent >>= 1LL;
    }
    return result;
}

int64 ll_gcd(int64 a, int64 b) {
    while (b != 0) {
        int64 t = a % b;
        a = b;
        b = t;
    }
    return a;
}

const int SIEVE_LIMIT = 2000000;
vector<int> primes;
vector<int> prev_prime_small;
vector<char> is_composite_small;

bool is_prime_fast(int64 n) {
    if (n < 2) {
        return false;
    }
    if (n <= SIEVE_LIMIT) {
        return !is_composite_small[(size_t)n];
    }
    static const int64 primorial = 614889782588491410LL;
    if (ll_gcd(n, primorial) > 1) {
        return false;
    }
    int64 d = n - 1;
    int s = 0;
    while ((d & 1LL) == 0) {
        d >>= 1LL;
        ++s;
    }
    static const int64 bases[] = {2, 3, 5, 7, 11};
    for (int64 a : bases) {
        int64 x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) {
            continue;
        }
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mul_mod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) {
            return false;
        }
    }
    return true;
}

int64 prev_prime(int64 x) {
    if (x < 2) {
        return -1;
    }
    if (x <= SIEVE_LIMIT) {
        return prev_prime_small[(size_t)x];
    }
    if ((x & 1LL) == 0) {
        --x;
    }
    while (x >= 2) {
        if (is_prime_fast(x)) {
            return x;
        }
        x -= 2;
    }
    return -1;
}

int64 iroot(int64 value, int e) {
    if (e == 1) {
        return value;
    }
    long double approx = pow((long double)value, 1.0L / (long double)e);
    int64 r = (int64)(approx);
    if (r < 1) {
        r = 1;
    }
    auto pow_leq = [&](int64 base) -> bool {
        i128 result = 1;
        for (int i = 0; i < e; ++i) {
            result *= base;
            if (result > value) {
                return false;
            }
        }
        return true;
    };
    while (pow_leq(r + 1)) {
        ++r;
    }
    while (!pow_leq(r)) {
        --r;
    }
    return r;
}

int64 pow_int_cap(int64 base, int e, int64 cap) {
    i128 result = 1;
    for (int i = 0; i < e; ++i) {
        result *= base;
        if (result > cap) {
            return cap + 1;
        }
    }
    return (int64)result;
}

int64 best_answer;
int64 limit_n;

void dfs(int index, int64 prev_p, int64 current, vector<int> remaining) {
    if (best_answer == limit_n) {
        return;
    }
    if (best_answer >= 0 && current > 1 && (limit_n % current) >= (limit_n - best_answer)) {
        return;
    }
    int r = index + (int)remaining.size();
    if (index == r - 1) {
        int e = remaining[0];
        int64 bound = iroot(limit_n / current, e);
        if (bound <= prev_p) {
            return;
        }
        if (is_prime_fast(bound)) {
            int64 candidate = current * pow_int_cap(bound, e, limit_n);
            if (candidate > best_answer) {
                best_answer = candidate;
            }
            return;
        }
        if (bound - 1 > prev_p) {
            int64 upper = current * pow_int_cap(bound - 1, e, limit_n);
            if (upper <= best_answer) {
                return;
            }
        }
        int64 p_last = prev_prime(bound);
        if (p_last > prev_p) {
            int64 candidate = current * pow_int_cap(p_last, e, limit_n);
            if (candidate > best_answer) {
                best_answer = candidate;
            }
        }
        return;
    }
    sort(remaining.begin(), remaining.end(), greater<int>());
    for (size_t ei = 0; ei < remaining.size(); ++ei) {
        if (ei > 0 && remaining[ei] == remaining[ei - 1]) {
            continue;
        }
        int e = remaining[ei];
        vector<int> next_remaining = remaining;
        next_remaining.erase(next_remaining.begin() + ei);
        vector<int> sorted_desc = next_remaining;
        sort(sorted_desc.begin(), sorted_desc.end(), greater<int>());
        size_t start_index = upper_bound(primes.begin(), primes.end(), (int)prev_p) - primes.begin();
        for (size_t pi = start_index; pi < primes.size(); ++pi) {
            int64 p = primes[pi];
            int64 p_pow = pow_int_cap(p, e, limit_n);
            if (p_pow > limit_n / current) {
                break;
            }
            int64 next_current = current * p_pow;
            i128 min_completion = next_current;
            bool feasible = true;
            for (size_t j = 0; j < sorted_desc.size(); ++j) {
                if (pi + 1 + j >= primes.size()) {
                    feasible = false;
                    break;
                }
                int64 q = primes[pi + 1 + j];
                int64 q_pow = pow_int_cap(q, sorted_desc[j], limit_n);
                min_completion *= q_pow;
                if (min_completion > limit_n) {
                    feasible = false;
                    break;
                }
            }
            if (!feasible) {
                break;
            }
            dfs(index + 1, p, next_current, next_remaining);
            if (best_answer == limit_n) {
                return;
            }
        }
    }
}

void generate_patterns(int remaining_k, int min_factor, vector<int>& current, vector<vector<int> >& patterns) {
    if (remaining_k == 1) {
        patterns.push_back(current);
        return;
    }
    for (int f = min_factor; f <= remaining_k; ++f) {
        if (remaining_k % f == 0) {
            current.push_back(f - 1);
            generate_patterns(remaining_k / f, f, current, patterns);
            current.pop_back();
        }
    }
}

bool pattern_order(const vector<int>& a, const vector<int>& b) {
    if (a.size() != b.size()) {
        return a.size() > b.size();
    }
    int min_a = *min_element(a.begin(), a.end());
    int min_b = *min_element(b.begin(), b.end());
    return min_a < min_b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    is_composite_small.assign(SIEVE_LIMIT + 1, 0);
    for (int i = 2; i <= SIEVE_LIMIT; ++i) {
        if (!is_composite_small[i]) {
            primes.push_back(i);
            if (1LL * i * i <= SIEVE_LIMIT) {
                for (int j = i * i; j <= SIEVE_LIMIT; j += i) {
                    is_composite_small[j] = 1;
                }
            }
        }
    }
    prev_prime_small.assign(SIEVE_LIMIT + 1, -1);
    int last_prime = -1;
    for (int i = 0; i <= SIEVE_LIMIT; ++i) {
        if (i >= 2 && !is_composite_small[i]) {
            last_prime = i;
        }
        prev_prime_small[i] = last_prime;
    }

    int test_count;
    if (!(cin >> test_count)) {
        return 0;
    }
    unordered_map<int64, int64> cache;
    for (int tc = 0; tc < test_count; ++tc) {
        int64 n;
        int k;
        cin >> n >> k;
        if (k == 1) {
            cout << 1 << '\n';
            continue;
        }
        int64 cache_key = n * 64 + k;
        auto cached = cache.find(cache_key);
        if (cached != cache.end()) {
            cout << cached->second << '\n';
            continue;
        }
        limit_n = n;
        best_answer = -1;
        vector<vector<int> > patterns;
        vector<int> current_pattern;
        generate_patterns(k, 2, current_pattern, patterns);
        sort(patterns.begin(), patterns.end(), pattern_order);
        for (size_t i = 0; i < patterns.size(); ++i) {
            dfs(0, 1, 1, patterns[i]);
            if (best_answer == limit_n) {
                break;
            }
        }
        cache[cache_key] = best_answer;
        cout << best_answer << '\n';
    }
    return 0;
}
