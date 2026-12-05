#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exp) {
    long long result = 1;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAX_N = 200500;
    vector<long long> factorial(MAX_N + 1), inv_factorial(MAX_N + 1);
    factorial[0] = 1;
    for (int i = 1; i <= MAX_N; ++i) factorial[i] = factorial[i - 1] * i % MOD;
    inv_factorial[MAX_N] = mod_pow(factorial[MAX_N], MOD - 2);
    for (int i = MAX_N; i > 0; --i) inv_factorial[i - 1] = inv_factorial[i] * i % MOD;

    auto choose = [&](long long n, long long k) -> long long {
        if (k < 0 || k > n) return 0;
        return factorial[n] * inv_factorial[k] % MOD * inv_factorial[n - k] % MOD;
    };

    int T;
    if (!(cin >> T)) return 0;
    while (T-- > 0) {
        long long X, Y;
        cin >> X >> Y;
        // Unlabeled count: Cat_X * (2X+1)/(2X+2Y+1) * C(2X+2Y+1, Y).
        long long catalan_x = choose(2 * X, X) * mod_pow(X + 1, MOD - 2) % MOD;
        long long raney = (2 * X + 1) % MOD * mod_pow(2 * X + 2 * Y + 1, MOD - 2) % MOD;
        raney = raney * choose(2 * X + 2 * Y + 1, Y) % MOD;
        long long answer = catalan_x * raney % MOD;
        // Label the distinguishable pairs.
        answer = answer * factorial[X] % MOD * factorial[Y] % MOD;
        cout << answer << '\n';
    }
    return 0;
}
