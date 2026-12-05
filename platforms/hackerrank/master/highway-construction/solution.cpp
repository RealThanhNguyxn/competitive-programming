#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000009LL;

long long mod_pow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

// Sum_{i=1}^{m} i^k modulo MOD, by Lagrange interpolation.
long long power_sum(long long m, int k) {
    if (m <= 0) return 0;
    int d = k + 1;  // degree of the prefix-sum polynomial
    vector<long long> y(d + 1, 0);
    for (int i = 1; i <= d; ++i) {
        y[i] = (y[i - 1] + mod_pow(i, k)) % MOD;
    }
    if (m <= d) return y[m];

    vector<long long> factorial(d + 1), inv_factorial(d + 1);
    factorial[0] = 1;
    for (int i = 1; i <= d; ++i) factorial[i] = factorial[i - 1] * i % MOD;
    inv_factorial[d] = mod_pow(factorial[d], MOD - 2);
    for (int i = d; i > 0; --i) inv_factorial[i - 1] = inv_factorial[i] * i % MOD;

    long long x = m % MOD;
    vector<long long> prefix(d + 1), suffix(d + 1);
    for (int i = 0; i <= d; ++i) {
        long long diff = (x - i + MOD) % MOD;
        prefix[i] = diff * (i > 0 ? prefix[i - 1] : 1) % MOD;
    }
    for (int i = d; i >= 0; --i) {
        long long diff = (x - i + MOD) % MOD;
        suffix[i] = diff * (i < d ? suffix[i + 1] : 1) % MOD;
    }

    long long result = 0;
    for (int i = 0; i <= d; ++i) {
        long long numerator = (i > 0 ? prefix[i - 1] : 1) * (i < d ? suffix[i + 1] : 1) % MOD;
        long long denominator = inv_factorial[i] * inv_factorial[d - i] % MOD;
        long long term = y[i] * numerator % MOD * denominator % MOD;
        if ((d - i) % 2 == 1) {
            result = (result - term + MOD) % MOD;
        } else {
            result = (result + term) % MOD;
        }
    }
    return result;
}

int highwayConstruction(long n, int k) {
    if (n <= 1) return 0;
    // Highways from cities 1..n-2 to city n: lengths 2..n-1.
    long long total = (power_sum(n - 1, k) - 1 + MOD) % MOD;
    return (int)total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    if (!(cin >> q)) return 0;
    while (q-- > 0) {
        long n;
        int k;
        cin >> n >> k;
        cout << highwayConstruction(n, k) << '\n';
    }
    return 0;
}
