#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exp, long long mod) {
    long long result = 1 % mod;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    if (!(cin >> n)) return 0;
    // The tower has 3^n blocks, each with 3 color choices: answer 3^(3^n).
    // By Fermat's little theorem, reduce the exponent modulo MOD - 1.
    long long exponent = mod_pow(3, n, MOD - 1);
    cout << mod_pow(3, exponent, MOD) << '\n';
    return 0;
}
