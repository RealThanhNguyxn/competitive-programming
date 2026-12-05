#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using i128 = __int128_t;

const ll MOD = 998244353;

ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

struct Frac {
    ll num, den;
    ll weight;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<ll> a(n), b(n);
        for (auto &x : a) cin >> x;
        for (auto &x : b) cin >> x;

        if (n == 1) {
            cout << 0 << '\n';
            continue;
        }

        sort(b.begin(), b.end());

        vector<pair<ll, ll>> vals;
        for (int i = 0; i < n; ) {
            int j = i;
            while (j < n && b[j] == b[i]) j++;
            vals.push_back({b[i], j - i});
            i = j;
        }

        vector<Frac> frac;
        int m = vals.size();
        frac.reserve(m * m);

        for (auto [x, fx] : vals) {
            for (auto [y, fy] : vals) {
                frac.push_back({x, y, fx * fy});
            }
        }

        sort(frac.begin(), frac.end(), [](const Frac &A, const Frac &B) {
            return (i128)A.num * B.den < (i128)B.num * A.den;
        });

        int sz = frac.size();
        vector<ll> pref(sz + 1, 0);
        for (int i = 0; i < sz; i++) {
            pref[i + 1] = pref[i] + frac[i].weight;
        }

        auto countGreater = [&](ll ai, ll aj) -> ll {
            int l = 0, r = sz;

            // Find first frac[num/den] > aj/ai
            // num / den <= aj / ai  <=>  num * ai <= den * aj
            while (l < r) {
                int mid = (l + r) / 2;
                if ((i128)frac[mid].num * ai <= (i128)frac[mid].den * aj) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }

            return 1LL * n * n - pref[l];
        };

        ll total = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                ll cnt = countGreater(a[i], a[j]);

                // Remove invalid pairs where the same b-index is used twice.
                if (a[i] > a[j]) cnt -= n;

                total += cnt;
            }
        }

        ll denom = 1LL * n * (n - 1) % MOD;
        ll ans = total % MOD * modpow(denom, MOD - 2) % MOD;

        cout << ans << '\n';
    }

    return 0;
}