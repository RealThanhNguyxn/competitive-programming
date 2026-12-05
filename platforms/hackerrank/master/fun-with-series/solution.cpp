#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

using namespace std;

const long long MOD = 1000000007LL;
long long param_a;
long long param_b;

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

// Element u + v*alpha of F_MOD[alpha] / (alpha^2 - a*alpha - b).
struct Quad {
    long long u;
    long long v;
};

Quad quad_add(const Quad& x, const Quad& y) {
    return {(x.u + y.u) % MOD, (x.v + y.v) % MOD};
}

Quad quad_sub(const Quad& x, const Quad& y) {
    return {(x.u - y.u + MOD) % MOD, (x.v - y.v + MOD) % MOD};
}

Quad quad_neg(const Quad& x) {
    return {(MOD - x.u) % MOD, (MOD - x.v) % MOD};
}

Quad quad_mul(const Quad& x, const Quad& y) {
    __int128 uu = static_cast<__int128>(x.u) * y.u;
    __int128 vv = static_cast<__int128>(x.v) * y.v;
    __int128 uv = static_cast<__int128>(x.u) * y.v + static_cast<__int128>(x.v) * y.u;
    long long new_u = static_cast<long long>((uu + param_b * vv) % MOD);
    long long new_v = static_cast<long long>((uv + param_a * vv) % MOD);
    return {new_u, new_v};
}

Quad quad_pow(Quad base, long long exponent) {
    Quad result = {1, 0};
    while (exponent > 0) {
        if (exponent & 1LL) {
            result = quad_mul(result, base);
        }
        base = quad_mul(base, base);
        exponent >>= 1LL;
    }
    return result;
}

// Element A + B*i with A, B in the quadratic ring above.
struct QuadComplex {
    Quad a;
    Quad b;
};

QuadComplex qc_mul(const QuadComplex& x, const QuadComplex& y) {
    Quad ac = quad_mul(x.a, y.a);
    Quad bd = quad_mul(x.b, y.b);
    Quad ad = quad_mul(x.a, y.b);
    Quad bc = quad_mul(x.b, y.a);
    return {quad_sub(ac, bd), quad_add(ad, bc)};
}

// Ordinary complex number modulo MOD (for the roots-of-unity filter).
struct Complex {
    long long re;
    long long im;
};

Complex rotate_i(Complex z, int k) {
    k = ((k % 4) + 4) % 4;
    if (k == 0) return z;
    if (k == 1) return {(MOD - z.im) % MOD, z.re};
    if (k == 2) return {(MOD - z.re) % MOD, (MOD - z.im) % MOD};
    return {z.im, (MOD - z.re) % MOD};
}

// S1(p) and S2(p): sums of positive / absolute negative c_i.
// c_i = (-1)^i e_i(r_0..r_p) with r_k = alpha^{p-k} beta^k, and
// sign(c_i) = (-1)^{i(i+1)/2}, so the sums split by i mod 4 and
// come from evaluating prod (x - r_k) at x = 1, -1, i, -i.
pair<long long, long long> compute_s1_s2(long long p) {
    Quad alpha = {0, 1};
    Quad beta = {param_a, MOD - 1};
    long long inv_b = mod_pow(param_b, MOD - 2, MOD);
    Quad alpha_inv = {(MOD - param_a * inv_b % MOD) % MOD, inv_b};
    Quad ratio = quad_mul(beta, alpha_inv);  // beta / alpha
    Quad root = quad_pow(alpha, p);          // r_0 = alpha^p

    Quad prod_one = {1, 0};
    Quad prod_minus_one = {1, 0};
    QuadComplex prod_i = {{1, 0}, {0, 0}};
    QuadComplex prod_minus_i = {{1, 0}, {0, 0}};
    for (long long k = 0; k <= p; ++k) {
        prod_one = quad_mul(prod_one, {(1 - root.u + MOD) % MOD, (MOD - root.v) % MOD});
        prod_minus_one = quad_mul(prod_minus_one,
                                  {(MOD - 1 - root.u + MOD) % MOD, (MOD - root.v) % MOD});
        Quad neg_root = quad_neg(root);
        prod_i = qc_mul(prod_i, {neg_root, {1, 0}});
        prod_minus_i = qc_mul(prod_minus_i, {neg_root, {MOD - 1, 0}});
        root = quad_mul(root, ratio);
    }
    long long c_one = prod_one.u;
    long long c_minus_one = prod_minus_one.u;
    Complex c_i = {prod_i.a.u, prod_i.b.u};
    Complex c_minus_i = {prod_minus_i.a.u, prod_minus_i.b.u};

    Complex s0 = {c_one, 0};
    Complex s1 = rotate_i(c_minus_i, static_cast<int>((p + 1) % 4));
    Complex s2 = {(p % 2 == 1) ? c_minus_one : (MOD - c_minus_one) % MOD, 0};
    Complex s3 = rotate_i(c_i, static_cast<int>((3 * (p + 1)) % 4));
    Complex sums[4] = {s0, s1, s2, s3};

    long long inv4 = mod_pow(4, MOD - 2, MOD);
    long long class_sum[4];
    for (int m = 0; m < 4; ++m) {
        Complex total = {0, 0};
        for (int j = 0; j < 4; ++j) {
            Complex term = rotate_i(sums[j], -(j * m));
            total.re = (total.re + term.re) % MOD;
            total.im = (total.im + term.im) % MOD;
        }
        class_sum[m] = total.re * inv4 % MOD;
    }
    long long s1_val = (class_sum[0] + class_sum[3]) % MOD;
    long long s2_val = (MOD - (class_sum[1] + class_sum[2]) % MOD) % MOD;
    return {s1_val, s2_val};
}

struct Query {
    int type;
    long long x;
    long long y;
    long long z;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b;
    int q;
    if (!(cin >> a >> b >> q)) {
        return 0;
    }
    param_a = a % MOD;
    param_b = b % MOD;
    vector<Query> queries;
    queries.reserve(q);
    long long max_r = 0;
    long long max_v = 0;
    for (int i = 0; i < q; ++i) {
        int type;
        cin >> type;
        if (type == 1) {
            long long l, r;
            cin >> l >> r;
            queries.push_back({1, l, r, 0});
            max_r = max(max_r, r);
        } else {
            long long p, u, v;
            cin >> p >> u >> v;
            queries.push_back({2, p, u, v});
            max_v = max(max_v, v);
        }
    }

    // Prefix counts for type-1 queries: index 0 = S1 > S2,
    // 1 = S1 < S2, 2 = equal.
    vector<array<long long, 3>> pref_counts(max_r + 1);
    pref_counts[0] = {0, 0, 0};
    for (long long p = 1; p <= max_r; ++p) {
        pair<long long, long long> s = compute_s1_s2(p);
        pref_counts[p] = pref_counts[p - 1];
        if (s.first > s.second) {
            pref_counts[p][0]++;
        } else if (s.first < s.second) {
            pref_counts[p][1]++;
        } else {
            pref_counts[p][2]++;
        }
    }

    // Prefix products of G_i modulo MOD, tracking zero factors.
    vector<long long> g(max_v + 1, 0);
    if (max_v >= 1) {
        g[1] = 1;
    }
    for (long long i = 2; i <= max_v; ++i) {
        g[i] = (param_a * g[i - 1] + param_b * g[i - 2]) % MOD;
    }
    vector<long long> pref_prod(max_v + 1, 1);
    vector<long long> zero_count(max_v + 1, 0);
    for (long long i = 1; i <= max_v; ++i) {
        zero_count[i] = zero_count[i - 1] + (g[i] == 0 ? 1 : 0);
        pref_prod[i] = g[i] == 0 ? pref_prod[i - 1] : pref_prod[i - 1] * g[i] % MOD;
    }

    for (const Query& query : queries) {
        if (query.type == 1) {
            long long l = query.x;
            long long r = query.y;
            cout << pref_counts[r][0] - pref_counts[l - 1][0] << ' '
                 << pref_counts[r][1] - pref_counts[l - 1][1] << ' '
                 << pref_counts[r][2] - pref_counts[l - 1][2] << '\n';
        } else {
            long long p = query.x;
            long long u = query.y;
            long long v = query.z;
            if (zero_count[v] - zero_count[u - 1] > 0) {
                cout << 0 << '\n';
                continue;
            }
            long long base = pref_prod[v] * mod_pow(pref_prod[u - 1], MOD - 2, MOD) % MOD;
            // z_i = 2i - p - 2 and w = b^{C(p+2,3)}; the exponent
            // is w + |sum z_i|, reduced modulo MOD - 1.
            __int128 comb = static_cast<__int128>(p) * (p + 1) * (p + 2) / 6;
            long long w_mod = mod_pow(b % (MOD - 1), static_cast<long long>(comb), MOD - 1);
            long long phi = (v - u + 1) * (u + v - p - 2);
            if (phi < 0) {
                phi = -phi;
            }
            long long exponent = (w_mod + phi % (MOD - 1)) % (MOD - 1);
            cout << mod_pow(base, exponent, MOD) << '\n';
        }
    }
    return 0;
}
