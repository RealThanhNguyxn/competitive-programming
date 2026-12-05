#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

long long mod_pow(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = (r * a) % MOD;
        a = (a * a) % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    // Constraints N, M <= 1000 => need factorial up to (N+M-1) <= 1999
    const int MAXF = 2005;
    vector<long long> fact(MAXF), invfact(MAXF);
    fact[0] = 1;
    for (int i = 1; i < MAXF; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[MAXF - 1] = mod_pow(fact[MAXF - 1], MOD - 2);
    for (int i = MAXF - 2; i >= 0; i--) invfact[i] = invfact[i + 1] * (i + 1) % MOD;

    while (T--) {
        int N, M;
        cin >> N >> M;

        int n = N + M - 1;     // total remaining positions after fixing leading '1'
        int r = N;             // choose positions for zeros (or ones, same)

        long long ans = fact[n];
        ans = ans * invfact[r] % MOD;
        ans = ans * invfact[n - r] % MOD;
        cout << ans << "\n";
    }
    return 0;
}
