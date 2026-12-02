#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

// PowerSum(x, k) = sum_{i=1}^x i^k as a polynomial in x of
// degree k + 1. Coefficients are extracted once by Lagrange
// interpolation at points 0..k+1, then evaluated by Horner.
struct PowerSum {
    int degree;
    vector<long long> coeff;  // coeff[j] multiplies x^j

    explicit PowerSum(int k) : degree(k + 1) {
        int n = k + 2;  // interpolation points 0..k+1
        vector<long long> y(n, 0);
        for (int i = 1; i < n; i++) {
            y[i] = (y[i - 1] + mod_pow(i, k)) % MOD;
        }
        vector<long long> fact(n + 1, 1), inv_fact(n + 1, 1);
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
        inv_fact[n] = mod_pow(fact[n], MOD - 2);
        for (int i = n; i > 0; i--) inv_fact[i - 1] = inv_fact[i] * i % MOD;

        coeff.assign(degree + 1, 0);
        vector<long long> poly;
        for (int i = 0; i < n; i++) {
            // Coefficients of prod_{j != i} (x - j).
            poly.assign(1, 1);
            for (int j = 0; j < n; j++) {
                if (j == i) continue;
                vector<long long> next(poly.size() + 1, 0);
                for (size_t t = 0; t < poly.size(); t++) {
                    next[t + 1] = (next[t + 1] + poly[t]) % MOD;
                    next[t] = (next[t] - poly[t] * j % MOD + MOD) % MOD;
                }
                poly = next;
            }
            long long inv_denom = inv_fact[i] * inv_fact[n - 1 - i] % MOD;
            if ((n - 1 - i) % 2 == 1) inv_denom = (MOD - inv_denom) % MOD;
            long long scale = y[i] * inv_denom % MOD;
            for (size_t t = 0; t < poly.size(); t++) {
                coeff[t] = (coeff[t] + scale * poly[t]) % MOD;
            }
        }
    }

    long long eval(long long x) const {
        long long xm = x % MOD;
        long long result = 0;
        for (int j = degree; j >= 0; j--) {
            result = (result * xm + coeff[j]) % MOD;
        }
        return result;
    }
};

// floor(m / prod) for m, prod <= 1e12, via a double
// approximation with exact correction.
inline long long fast_div(long long m, long long prod) {
    long long q = (long long)((double)m / (double)prod);
    while (prod * (q + 1) <= m) ++q;
    while (prod * q > m) --q;
    return q;
}

long long m;
const long long* s_data;
const long long* s_pow_data;
int s_size;
const PowerSum* power_sum;
long long threshold;
vector<long long> bucket;  // bucket[q]: weights with m / prod == q
long long direct_total;

// Inclusion-exclusion over subsets of s. Subsets whose product
// exceeds the threshold are accumulated into buckets keyed by
// q = m / product, so each distinct power sum is evaluated
// only once.
void dfs(int idx, long long prod, long long prod_pow, int sign) {
    if (prod > threshold) {
        long long q = fast_div(m, prod);
        bucket[q] += sign > 0 ? prod_pow : -prod_pow;
    } else {
        long long term = prod_pow * power_sum->eval(fast_div(m, prod)) % MOD;
        direct_total = (direct_total + (sign > 0 ? term : MOD - term)) % MOD;
    }
    for (int j = idx + 1; j < s_size; j++) {
        if (prod > m / s_data[j]) break;
        dfs(j, prod * s_data[j], prod_pow * s_pow_data[j] % MOD, -sign);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    if (!(cin >> q)) return 0;
    while (q--) {
        int n, k;
        cin >> n >> k >> m;
        vector<long long> input(n);
        bool has_one = false;
        for (int i = 0; i < n; i++) {
            cin >> input[i];
            if (input[i] == 1) has_one = true;
        }
        if (has_one) {
            cout << 0 << '\n';
            continue;
        }
        sort(input.begin(), input.end());
        vector<long long> s, s_pow;
        for (long long v : input) {
            if (v <= m) {
                s.push_back(v);
                s_pow.push_back(mod_pow(v % MOD, k));
            }
        }
        PowerSum ps(k);
        power_sum = &ps;
        s_data = s.data();
        s_pow_data = s_pow.data();
        s_size = (int)s.size();

        threshold = min(m, 1000000LL);
        bucket.assign((size_t)(m / threshold + 2), 0);
        direct_total = ps.eval(m);
        for (int i = 0; i < s_size; i++) {
            dfs(i, s[i], s_pow[i], -1);
        }
        long long answer = direct_total;
        for (size_t qq = 0; qq < bucket.size(); qq++) {
            long long w = bucket[qq] % MOD;
            if (w != 0) {
                answer = (answer + (w + MOD) % MOD * ps.eval((long long)qq)) % MOD;
            }
        }
        cout << (answer % MOD + MOD) % MOD << '\n';
    }
    return 0;
}
