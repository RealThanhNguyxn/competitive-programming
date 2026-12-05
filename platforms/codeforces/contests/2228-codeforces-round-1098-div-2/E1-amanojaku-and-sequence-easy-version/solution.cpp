#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MOD = 998244353;
const int MAXF = 1300005; // 1e6 + 3e5 + safety

ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

vector<ll> fact, invfact;

ll C(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * invfact[r] % MOD * invfact[n - r] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fact.assign(MAXF, 1);
    invfact.assign(MAXF, 1);

    for (int i = 1; i < MAXF; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    invfact[MAXF - 1] = modpow(fact[MAXF - 1], MOD - 2);
    for (int i = MAXF - 2; i >= 0; i--) {
        invfact[i] = invfact[i + 1] * (i + 1) % MOD;
    }

    int T;
    cin >> T;

    while (T--) {
        int n, q;
        cin >> n >> q;

        vector<ll> a(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];

        while (q--) {
            int op, l, r;
            ll m;
            cin >> op >> l >> r >> m;

            ll fixedSum = 0;
            int k = 0;

            for (int i = l; i <= r; i++) {
                if (a[i] == -1) k++;
                else fixedSum += a[i];
            }

            if (fixedSum > m) {
                cout << 0 << '\n';
                continue;
            }

            ll Xll = m - fixedSum;
            int X = (int)Xll;

            if (k == 0) {
                if (X != 0) {
                    cout << 0 << '\n';
                    continue;
                }

                ll pref = 0;
                ll ans = 0;

                for (int i = l; i <= r; i++) {
                    pref = (pref + a[i]) % MOD;
                    ans = (ans + pref * pref) % MOD;
                }

                cout << ans << '\n';
                continue;
            }

            ll N  = C(X + k - 1, k - 1);
            ll L1 = C(X + k - 1, k);
            ll A  = C(X + k, k + 1);
            ll B  = C(X + k - 1, k + 1);

            ll D = 0;
            ll cntFreePrefix = 0;
            ll ans = 0;

            for (int i = l; i <= r; i++) {
                if (a[i] == -1) {
                    cntFreePrefix++;
                } else {
                    D = (D + a[i]) % MOD;
                }

                ll rmod = cntFreePrefix % MOD;

                ll contribution = 0;
                contribution = (contribution + D * D % MOD * N) % MOD;
                contribution = (contribution + 2LL * D % MOD * rmod % MOD * L1) % MOD;
                contribution = (contribution + rmod * A) % MOD;
                contribution = (contribution + rmod * rmod % MOD * B) % MOD;

                ans = (ans + contribution) % MOD;
            }

            cout << ans << '\n';
        }
    }

    return 0;
}