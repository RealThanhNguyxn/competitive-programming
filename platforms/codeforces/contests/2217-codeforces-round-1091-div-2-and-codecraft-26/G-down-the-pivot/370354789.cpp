#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;

long long mod_pow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    vector<pair<int, int>> queries(T);
    int maxN = 0;
    for (auto &q : queries) {
        cin >> q.first >> q.second;
        maxN = max(maxN, q.first);
    }

    // factorials for combinations up to 2*maxN
    vector<long long> fac(2 * maxN + 1), ifac(2 * maxN + 1);
    fac[0] = 1;
    for (int i = 1; i <= 2 * maxN; ++i) fac[i] = fac[i - 1] * i % MOD;
    ifac[2 * maxN] = mod_pow(fac[2 * maxN], MOD - 2);
    for (int i = 2 * maxN; i >= 1; --i) ifac[i - 1] = ifac[i] * i % MOD;

    auto C = [&](int n, int r) -> long long {
        if (r < 0 || r > n) return 0;
        return fac[n] * ifac[r] % MOD * ifac[n - r] % MOD;
    };

    // Catalan numbers: number of ordered binary tree structures with i nodes
    vector<long long> cat(maxN + 1);
    for (int i = 0; i <= maxN; ++i) {
        cat[i] = C(2 * i, i) * mod_pow(i + 1, MOD - 2) % MOD;
    }

    vector<long long> bsK(maxN), bsK2(maxN);

    for (auto [n, k] : queries) {
        // Build BS(m, k) for m = 0..n-1
        bsK[0] = 1;
        for (int m = 1; m <= n - 1; ++m) {
            bsK[m] = (2LL * bsK[m - 1] - C(m - 1, k)) % MOD;
            if (bsK[m] < 0) bsK[m] += MOD;
        }

        // Build BS(m, k-2) for m = 0..n-1
        if (k - 2 < 0) {
            for (int m = 0; m <= n - 1; ++m) bsK2[m] = 0;
        } else {
            bsK2[0] = 1;
            for (int m = 1; m <= n - 1; ++m) {
                bsK2[m] = (2LL * bsK2[m - 1] - C(m - 1, k - 2)) % MOD;
                if (bsK2[m] < 0) bsK2[m] += MOD;
            }
        }

        long long ans = 0;
        for (int i = 0; i <= n - 1; ++i) {
            int j = n - 1 - i;

            long long good =
                (bsK[i] * bsK[j] - bsK2[i] * bsK2[j]) % MOD;
            if (good < 0) good += MOD;

            ans = (ans + cat[i] * cat[j] % MOD * good) % MOD;
        }

        cout << ans << '\n';
    }

    return 0;
}