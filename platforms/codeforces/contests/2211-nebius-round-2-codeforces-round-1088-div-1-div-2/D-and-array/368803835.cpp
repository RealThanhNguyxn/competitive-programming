#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;
static const int MAXN = 100000;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

long long fact[MAXN + 1], invfact[MAXN + 1];

long long C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    for (int i = 1; i <= MAXN; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[MAXN] = modpow(fact[MAXN], MOD - 2);
    for (int i = MAXN; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        vector<long long> b(n + 1);
        for (int i = 1; i <= n; i++) cin >> b[i];

        vector<long long> x(n + 1, 0);
        vector<int> active; // indices m with x[m] != 0

        for (int k = n; k >= 1; k--) {
            long long cur = b[k];
            for (int m : active) {
                cur = (cur - C(m, k) * x[m]) % MOD;
            }
            if (cur < 0) cur += MOD;
            x[k] = cur;          // exact, since x[k] < 2^29 < MOD
            if (x[k] != 0) active.push_back(k);
        }

        vector<int> ans(n, 0);

        for (int k = 1; k <= n; k++) {
            long long mask = x[k];
            for (int bit = 0; bit < 29; bit++) {
                if ((mask >> bit) & 1LL) {
                    for (int i = 0; i < k; i++) {
                        ans[i] |= (1 << bit);
                    }
                }
            }
        }

        for (int i = 0; i < n; i++) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }

    return 0;
}