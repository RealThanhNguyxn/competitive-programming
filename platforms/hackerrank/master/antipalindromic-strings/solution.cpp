#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exponent) {
    long long result = 1;
    base %= MOD;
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

    int test_cases;
    if (!(cin >> test_cases)) return 0;
    while (test_cases--) {
        long long n, m;
        cin >> n >> m;
        long long answer;
        if (n == 1) {
            answer = m % MOD;
        } else {
            answer = (m % MOD) * ((m - 1) % MOD) % MOD;
            answer = answer * mod_pow((m - 2) % MOD, n - 2) % MOD;
        }
        cout << answer << '\n';
    }
    return 0;
}
