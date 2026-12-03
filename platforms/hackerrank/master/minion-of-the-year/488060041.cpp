#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;

long long mod_pow(long long base, long long exponent, long long mod) {
    long long result = 1 % mod;
    base %= mod;
    while (exponent > 0) {
        if (exponent & 1LL) {
            result = result * base % mod;
        }
        base = base * base % mod;
        exponent >>= 1LL;
    }
    return result;
}

long long mod_inverse(long long value, long long mod) {
    long long old_r = value;
    long long r = mod;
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
    long long inverse = old_s % mod;
    if (inverse < 0) {
        inverse += mod;
    }
    return inverse;
}

// Sum_{0 <= i < n} floor((a*i + b) / m), AtCoder Library floor_sum.
i128 floor_sum(long long n, long long m, long long a, long long b) {
    i128 answer = 0;
    while (true) {
        if (a >= m) {
            answer += (i128)(n - 1) * n * (a / m) / 2;
            a %= m;
        }
        if (b >= m) {
            answer += (i128)n * (b / m);
            b %= m;
        }
        i128 y_max = (i128)a * n + b;
        if (y_max < m) {
            break;
        }
        n = (long long)(y_max / m);
        b = (long long)(y_max % m);
        swap(m, a);
    }
    return answer;
}

struct DiscreteLog {
    long long prime = 2;
    long long order = 1;
    long long step = 1;
    long long inv_step_factor = 1;
    unordered_map<long long, long long> baby;
    unordered_map<long long, long long> cache;

    DiscreteLog() = default;

    DiscreteLog(long long prime_value, const vector<int>& small_primes) : prime(prime_value) {
        order = prime - 1;
        if (order <= 1) {
            return;
        }
        long long rest = order;
        vector<long long> factors;
        for (int p : small_primes) {
            if (1LL * p * p > rest) {
                break;
            }
            if (rest % p == 0) {
                factors.push_back(p);
                while (rest % p == 0) {
                    rest /= p;
                }
            }
        }
        if (rest > 1) {
            factors.push_back(rest);
        }
        long long generator = 2;
        for (; generator < prime; ++generator) {
            bool ok = true;
            for (long long factor : factors) {
                if (mod_pow(generator, order / factor, prime) == 1) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                break;
            }
        }
        step = min<long long>(200000LL, order);
        baby.reserve(step * 2);
        long long current = 1;
        for (long long j = 0; j < step; ++j) {
            if (baby.find(current) == baby.end()) {
                baby[current] = j;
            }
            current = current * generator % prime;
        }
        inv_step_factor = mod_pow(mod_pow(generator, step, prime), prime - 2, prime);
    }

    long long log_value(long long target) {
        if (order <= 1) {
            return 0;
        }
        auto cached = cache.find(target);
        if (cached != cache.end()) {
            return cached->second;
        }
        long long current = target;
        long long answer = 0;
        for (long long k = 0;; ++k) {
            auto it = baby.find(current);
            if (it != baby.end()) {
                answer = k * step + it->second;
                break;
            }
            current = current * inv_step_factor % prime;
        }
        cache[target] = answer;
        return answer;
    }
};

// Decide whether some X >= 1 gives A'X + B*y(X) <= limit,
// where y(X) = ((alpha*X - 1) mod my) + 1.
bool feasible(long long limit, i128 a_prime, long long b_value, long long alpha, long long my) {
    if ((i128)limit < a_prime + b_value) {
        return false;
    }
    long long x_max = (long long)(((i128)limit - b_value) / a_prime);
    if (x_max > my) {
        x_max = my;
    }
    if (x_max < 1) {
        return false;
    }
    i128 sum1 = floor_sum(x_max + 1, my, alpha, my - 1) - x_max;
    i128 c_value = a_prime + (i128)b_value * alpha;
    i128 m2 = (i128)b_value * my;
    i128 b0 = m2 - 1 - limit;
    long long q = (long long)(b0 / m2);
    if (b0 < 0 && b0 % m2 != 0) {
        q -= 1;
    }
    long long r = (long long)(b0 - (i128)q * m2);
    i128 sum2 = floor_sum(x_max + 1, (long long)m2, (long long)c_value, r) + (i128)q * x_max;
    i128 total = sum1 - sum2 + x_max;
    return total > 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int sieve_limit = 100000;
    vector<int> small_primes;
    vector<bool> is_composite(sieve_limit + 1, false);
    for (int i = 2; i <= sieve_limit; ++i) {
        if (!is_composite[i]) {
            small_primes.push_back(i);
            if (1LL * i * i <= sieve_limit) {
                for (int j = i * i; j <= sieve_limit; j += i) {
                    is_composite[j] = true;
                }
            }
        }
    }

    int test_count;
    if (!(cin >> test_count)) {
        return 0;
    }
    for (int tc = 0; tc < test_count; ++tc) {
        long long prime;
        int query_count;
        cin >> prime >> query_count;
        DiscreteLog discrete_log(prime, small_primes);
        long long order = prime - 1;
        for (int i = 0; i < query_count; ++i) {
            long long a_value;
            long long b_value;
            long long c_value;
            long long d_value;
            cin >> a_value >> b_value >> c_value >> d_value;
            long long c_mod = c_value % prime;
            long long d_mod = d_value % prime;
            if (prime == 2) {
                if (c_mod == d_mod) {
                    cout << a_value + b_value << '\n';
                } else {
                    cout << "wala\n";
                }
                continue;
            }
            if (c_mod == 0 && d_mod == 0) {
                cout << a_value + b_value << '\n';
                continue;
            }
            if (c_mod == 0 || d_mod == 0) {
                cout << "wala\n";
                continue;
            }
            long long u = discrete_log.log_value(c_mod);
            long long v = discrete_log.log_value(d_mod);
            long long dv = std::gcd(v, order);
            long long my = order / dv;
            long long gu = std::gcd(u, dv);
            long long dx = dv / gu;
            i128 a_prime = (i128)a_value * dx;
            if (my == 1) {
                i128 answer = a_prime + b_value;
                cout << (long long)answer << '\n';
                continue;
            }
            long long inv_v = mod_inverse((v / dv) % my, my);
            long long alpha = (long long)(((i128)(u / gu % my) * inv_v) % my);
            i128 answer = 0;
            if (a_value == 0 && b_value == 0) {
                answer = 0;
            } else if (b_value == 0) {
                answer = a_prime;
            } else if (a_value == 0) {
                answer = (i128)b_value * std::gcd(alpha, my);
            } else {
                long long low = -1;
                i128 high128 = a_prime + (i128)b_value * my;
                long long high = (long long)high128;
                while (high - low > 1) {
                    long long mid = low + (high - low) / 2;
                    if (feasible(mid, a_prime, b_value, alpha, my)) {
                        high = mid;
                    } else {
                        low = mid;
                    }
                }
                answer = high;
            }
            cout << (long long)answer << '\n';
        }
    }
    return 0;
}
