#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exponent) {
    long long result = 1;
    while (exponent > 0) {
        if (exponent & 1) result = result * base % MOD;
        base = base * base % MOD;
        exponent >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    if (!(cin >> n >> m)) return 0;
    long long a = min(n, m);
    long long b = max(n, m);

    long long factorial = 1;
    long long product = 1;
    for (long long k = 1; k < a; ++k) {
        factorial = factorial * k % MOD;
        product = product * factorial % MOD;
    }
    factorial = factorial * a % MOD;  // a!
    long long answer = product * product % MOD;
    answer = answer * mod_pow(factorial, b - a + 1) % MOD;
    cout << answer << '\n';
    return 0;
}
