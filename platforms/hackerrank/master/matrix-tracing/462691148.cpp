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
    vector<pair<int,int>> tests;
    tests.reserve(T);

    int maxN = 0;
    for (int i = 0; i < T; i++) {
        int m, n;
        cin >> m >> n;
        tests.push_back({m, n});
        int N = m + n - 2;
        if (N > maxN) maxN = N;
    }

    vector<long long> fact(maxN + 1), invfact(maxN + 1);
    fact[0] = 1;
    for (int i = 1; i <= maxN; i++) fact[i] = fact[i - 1] * i % MOD;

    invfact[maxN] = mod_pow(fact[maxN], MOD - 2);
    for (int i = maxN; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    auto nCk = [&](int N, int K) -> long long {
        if (K < 0 || K > N) return 0;
        return fact[N] * invfact[K] % MOD * invfact[N - K] % MOD;
    };

    for (auto [m, n] : tests) {
        int N = m + n - 2;
        int K = m - 1;
        cout << nCk(N, K) << "\n";
    }
    return 0;
}
