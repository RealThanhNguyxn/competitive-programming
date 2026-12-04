#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 MOD = 1000000007LL;

int64 modpow(int64 base, int64 exp) {
    int64 result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1LL) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1LL;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int64 a, b, t;
    if (!(cin >> a >> b >> t)) return 0;
    const int64 inv2 = 500000004LL;
    int64 mean = (a + b) % MOD * inv2 % MOD;
    cout << modpow(mean, t) << "\n";
    return 0;
}
