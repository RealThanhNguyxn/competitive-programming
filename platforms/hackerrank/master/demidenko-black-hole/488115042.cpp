#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int64 modMul(int64 x, int64 y, int64 mod) {
    return (int64)((__int128)x * y % mod);
}

int64 modPow(int64 x, int64 e, int64 mod) {
    int64 r = 1 % mod;
    x %= mod;
    while (e > 0) {
        if (e & 1) r = modMul(r, x, mod);
        x = modMul(x, x, mod);
        e >>= 1;
    }
    return r;
}

// S(n) = sum_{k=0}^n k^a * b^k (mod M), with 0^0 = 1.
// S satisfies a linear recurrence with characteristic polynomial (x-1)(x-b)^(a+1);
// the n-th term is computed by linear-recurrence exponentiation (Kitamasa),
// using only additions and multiplications mod M.
long solve(long n, int a, long b, int m) {
    int64 mod = m;
    if (mod == 1) return 0;
    int64 bb = ((b % mod) + mod) % mod;
    int d = a + 2;  // recurrence order

    // Initial terms S(0..d-1).
    vector<int64> init(d, 0);
    int64 bpow = 1 % mod;
    int64 cur = 0;
    for (int k = 0; k < d; k++) {
        int64 term = modMul(modPow(k, a, mod), bpow, mod);
        cur += term;
        if (cur >= (int64)4e18) cur %= mod;
        init[k] = cur % mod;
        bpow = modMul(bpow, bb, mod);
    }
    if (n < d) return (long)init[n];

    // Characteristic polynomial (x-b)^(a+1) * (x-1), coefficients low -> high.
    vector<int64> poly(a + 2, 0);  // (x-b)^(a+1)
    poly[0] = 1;
    int deg = 0;
    for (int i = 0; i < a + 1; i++) {
        vector<int64> np(a + 2, 0);
        for (int j = 0; j <= deg; j++) {
            np[j] = (np[j] + modMul(poly[j], (mod - bb) % mod, mod)) % mod;
            np[j + 1] = (np[j + 1] + poly[j]) % mod;
        }
        poly = np;
        deg++;
    }
    // Multiply by (x-1): c[j] = poly[j-1] - poly[j]; x^d = sum_j rec[j] x^j with rec[j] = -c[j].
    vector<int64> rec(d, 0);
    for (int j = 0; j < d; j++) {
        int64 cj = (j > 0 ? poly[j - 1] : 0) - poly[j];
        rec[j] = ((-(cj % mod)) % mod + mod) % mod;
    }

    auto combine = [&](const vector<int64>& p, const vector<int64>& q) {
        vector<int64> tmp(2 * d, 0);
        for (int i = 0; i < d; i++) {
            if (!p[i]) continue;
            for (int j = 0; j < d; j++) {
                if (!q[j]) continue;
                tmp[i + j] = (tmp[i + j] + modMul(p[i], q[j], mod)) % mod;
            }
        }
        for (int k = 2 * d - 2; k >= d; k--) {
            if (!tmp[k]) continue;
            int64 coef = tmp[k];
            for (int j = 0; j < d; j++) {
                tmp[k - d + j] = (tmp[k - d + j] + modMul(coef, rec[j], mod)) % mod;
            }
        }
        tmp.resize(d);
        return tmp;
    };

    // Compute x^n mod characteristic polynomial.
    vector<int64> result(d, 0), base(d, 0);
    result[0] = 1;
    if (d > 1) base[1] = 1;
    else base[0] = rec[0];
    int64 e = n;
    while (e > 0) {
        if (e & 1) result = combine(result, base);
        base = combine(base, base);
        e >>= 1;
    }
    int64 ans = 0;
    for (int j = 0; j < d; j++) ans = (ans + modMul(result[j], init[j], mod)) % mod;
    return (long)ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long n, b;
        int a, m;
        cin >> n >> a >> b >> m;
        cout << solve(n, a, b, m) << "\n";
    }
    return 0;
}
