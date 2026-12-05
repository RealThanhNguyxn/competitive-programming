#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

int64 mul_mod(int64 a, int64 b, int64 mod) {
    return (int64)((i128)a * b % mod);
}

int64 pow_mod(int64 base, int64 exp, int64 mod) {
    int64 result = 1 % mod;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = mul_mod(result, base, mod);
        base = mul_mod(base, base, mod);
        exp >>= 1;
    }
    return result;
}

int64 ext_gcd(int64 a, int64 b, int64 &x, int64 &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int64 x1, y1;
    int64 g = ext_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return g;
}

// Inverse of a modulo mod, assuming gcd(a, mod) = 1.
int64 mod_inv(int64 a, int64 mod) {
    int64 x, y;
    ext_gcd(a, mod, x, y);
    x %= mod;
    if (x < 0) x += mod;
    return x;
}

// Remove all factors of p from x; returns the unit part, sets vp.
int64 strip_p(int64 x, int64 p, int &vp) {
    vp = 0;
    while (x % p == 0) {
        x /= p;
        ++vp;
    }
    return x;
}

// C(n, k) modulo prime power q = p^e, for small k.
int64 binom_small_mod_prime_power(int64 n, int64 k, int64 p, int e, int64 q) {
    if (k < 0 || k > n) return 0;
    if (q == 1) return 0;
    int64 v = 0;
    int64 u = 1 % q;
    for (int64 i = 1; i <= k; ++i) {
        int vp_num, vp_den;
        int64 unit_num = strip_p(n - k + i, p, vp_num);
        int64 unit_den = strip_p(i, p, vp_den);
        v += vp_num - vp_den;
        u = mul_mod(u, unit_num % q, q);
        u = mul_mod(u, mod_inv(unit_den % q, q), q);
    }
    if (v >= e) return 0;
    return mul_mod(u, pow_mod(p, v, q), q);
}

// C(n, j) modulo q = p^e for all j = 0..D, computed incrementally.
vector<int64> binom_row_mod_prime_power(int64 n, int D, int64 p, int e, int64 q) {
    vector<int64> result(D + 1, 0);
    if (q == 1) return result;
    int64 v = 0;
    int64 u = 1 % q;
    result[0] = 1 % q;
    for (int j = 0; j < D; ++j) {
        int vp_num, vp_den;
        int64 unit_num = strip_p(n - j, p, vp_num);
        int64 unit_den = strip_p(j + 1, p, vp_den);
        v += vp_num - vp_den;
        u = mul_mod(u, unit_num % q, q);
        u = mul_mod(u, mod_inv(unit_den % q, q), q);
        result[j + 1] = (v >= e) ? 0 : mul_mod(u, pow_mod(p, v, q), q);
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Primes up to 50000 for factoring MOD.
    const int SIEVE_MAX = 50000;
    vector<int> primes;
    vector<bool> is_composite(SIEVE_MAX + 1, false);
    for (int i = 2; i <= SIEVE_MAX; ++i) {
        if (!is_composite[i]) {
            primes.push_back(i);
            if ((int64)i * i <= SIEVE_MAX) {
                for (int j = i * i; j <= SIEVE_MAX; j += i) is_composite[j] = true;
            }
        }
    }

    int T;
    if (!(cin >> T)) return 0;
    while (T-- > 0) {
        int64 N, MOD;
        int M, K;
        cin >> N >> M >> K >> MOD;
        if (MOD == 1) {
            cout << 0 << '\n';
            continue;
        }
        if (N == M) {
            cout << 1 % MOD << '\n';
            continue;
        }
        int64 n = N - M;  // >= 1
        int D = (int)min<int64>((int64)K * M - 1, n - 1);
        if (D < 0) D = 0;

        // Pascal strip C[j][d] mod MOD for d <= K.
        vector<vector<int64>> C(D + 1, vector<int64>(K + 1, 0));
        for (int j = 0; j <= D; ++j) {
            C[j][0] = 1 % MOD;
            for (int d = 1; d <= min(K, j); ++d) {
                C[j][d] = (C[j - 1][d - 1] + C[j - 1][d]) % MOD;
            }
        }

        // r_j: functions from j labeled balls to M-1 boxes, capacity K.
        vector<int64> r(D + 1, 0), r_next(D + 1, 0);
        r[0] = 1 % MOD;
        for (int box = 0; box < M - 1; ++box) {
            fill(r_next.begin(), r_next.end(), 0);
            for (int j = 0; j <= D; ++j) {
                __int128 acc = 0;
                int d_max = min(K, j);
                for (int d = 0; d <= d_max; ++d) {
                    acc += (i128)C[j][d] * r[j - d];
                    if (acc > (i128)4e36) acc %= MOD;
                }
                r_next[j] = (int64)(acc % MOD);
            }
            r.swap(r_next);
        }

        // P_j = sum_{d<=K-1} C(j, d) r_{j-d}.
        vector<int64> P(D + 1, 0);
        for (int j = 0; j <= D; ++j) {
            __int128 acc = 0;
            int d_max = min(K - 1, j);
            for (int d = 0; d <= d_max; ++d) {
                acc += (i128)C[j][d] * r[j - d];
                if (acc > (i128)4e36) acc %= MOD;
            }
            P[j] = (int64)(acc % MOD);
        }

        // Factor MOD into prime powers.
        struct PrimePower { int64 p; int e; int64 q; };
        vector<PrimePower> factors;
        int64 rest = MOD;
        for (int prime : primes) {
            if ((int64)prime * prime > rest) break;
            if (rest % prime == 0) {
                int e = 0;
                int64 q = 1;
                while (rest % prime == 0) {
                    rest /= prime;
                    q *= prime;
                    ++e;
                }
                factors.push_back({prime, e, q});
            }
        }
        if (rest > 1) factors.push_back({rest, 1, rest});

        // C(N, M) and C(n-1, j) modulo MOD via CRT over prime powers.
        int64 comb_NM = 0;
        vector<int64> comb_row(D + 1, 0);
        {
            int64 x_nm = 0, prod = 1;
            vector<int64> x_row(D + 1, 0);
            for (auto &f : factors) {
                int64 r_nm = binom_small_mod_prime_power(N, M, f.p, f.e, f.q);
                vector<int64> r_row = binom_row_mod_prime_power(n - 1, D, f.p, f.e, f.q);
                int64 inv = mod_inv(prod % f.q, f.q);
                int64 t = mul_mod((r_nm - x_nm) % f.q < 0 ? (r_nm - x_nm) % f.q + f.q : (r_nm - x_nm) % f.q, inv, f.q);
                x_nm = (int64)((i128)x_nm + (i128)prod * t);
                for (int j = 0; j <= D; ++j) {
                    int64 diff = (r_row[j] - x_row[j]) % f.q;
                    if (diff < 0) diff += f.q;
                    int64 tj = mul_mod(diff, inv, f.q);
                    x_row[j] = (int64)((i128)x_row[j] + (i128)prod * tj);
                }
                prod *= f.q;
                x_nm %= MOD;
                for (int j = 0; j <= D; ++j) x_row[j] %= MOD;
            }
            comb_NM = x_nm;
            comb_row = x_row;
        }

        // Sum_j P_j * C(n-1, j) * n^{n-1-j}.
        int64 sum = 0;
        int64 pw = pow_mod(n % MOD, n - 1 - D, MOD);
        for (int j = D; j >= 0; --j) {
            sum = (sum + mul_mod(mul_mod(P[j], comb_row[j], MOD), pw, MOD)) % MOD;
            pw = mul_mod(pw, n % MOD, MOD);
        }

        int64 answer = mul_mod(mul_mod(M % MOD, comb_NM, MOD), sum, MOD);
        cout << answer << '\n';
    }
    return 0;
}
