#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
static const i64 MOD = 998244353;
static const int MAXN = 100000;
using B = bitset<MAXN + 1>;

static inline i64 norm(i64 v) {
    v %= MOD;
    if (v < 0) v += MOD;
    return v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        i64 x, y;
        string s;
        cin >> n >> x >> y >> s;

        // bf0: reachable +a with b=0   => c = +a*x
        // bf1: reachable +a with b=y   => c = +a*x + y
        // br0: reachable -a with b=0   => c = -a*x
        // br1: reachable -a with b=y   => c = -a*x + y
        B bf0, bf1, br0, br1;
        bf0.reset(); bf1.reset(); br0.reset(); br1.reset();
        bf0.set(0);
        br0.set(0);

        for (char ch : s) {
            B nbf0, nbf1, nbr0, nbr1;
            nbf0.reset(); nbf1.reset(); nbr0.reset(); nbr1.reset();

            // choose '0': c += x
            if (ch != '1') {
                nbf0 |= (bf0 << 1);
                nbf1 |= (bf1 << 1);
                nbr0 |= (br0 >> 1);
                nbr1 |= (br1 >> 1);
            }

            // choose '1': c = y - c
            if (ch != '0') {
                nbf0 |= br1;
                nbf1 |= br0;
                nbr0 |= bf1;
                nbr1 |= bf0;
            }

            // unify +0 and -0 states
            bool t0 = nbf0[0] | nbr0[0];
            nbf0[0] = nbr0[0] = t0;
            bool t1 = nbf1[0] | nbr1[0];
            nbf1[0] = nbr1[0] = t1;

            bf0 = nbf0; bf1 = nbf1; br0 = nbr0; br1 = nbr1;
        }

        auto f_from_ab = [&](i64 a, int bflag) -> i64 {
            // bflag=0 => b=0, bflag=1 => b=y
            i64 aa = a * a; // |a|<=n => aa<=1e10 fits in i64
            i64 num;
            if (bflag == 0) {
                // ( x(a^2+a) - y a + n y ) / 2
                num = x * (aa + a) - y * a + 1LL * n * y;
            } else {
                // ( x a^2 + (x+y)a + (n+1)y ) / 2
                num = x * aa + (x + y) * a + 1LL * (n + 1) * y;
            }
            return num / 2; // guaranteed integer
        };

        vector<i64> vals;
        vals.reserve(4 * (n + 1));

        for (int a = 0; a <= n; a++) {
            if (bf0[a]) vals.push_back(f_from_ab(a, 0));
            if (bf1[a]) vals.push_back(f_from_ab(a, 1));
        }
        for (int a = 1; a <= n; a++) {
            if (br0[a]) vals.push_back(f_from_ab(-a, 0));
            if (br1[a]) vals.push_back(f_from_ab(-a, 1));
        }

        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        i64 ans = 0;
        for (i64 v : vals) ans = (ans + norm(v)) % MOD;
        cout << ans << "\n";
    }
    return 0;
}
