#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;

struct Mint {
    int v;
    Mint(long long _v = 0) { v = int((_v % MOD + MOD) % MOD); }
    Mint& operator+=(const Mint& o) { v += o.v; if (v >= MOD) v -= MOD; return *this; }
    Mint& operator-=(const Mint& o) { v -= o.v; if (v < 0) v += MOD; return *this; }
    Mint& operator*=(const Mint& o) { v = int((long long)v * o.v % MOD); return *this; }
    friend Mint operator+(Mint a, const Mint& b) { return a += b; }
    friend Mint operator-(Mint a, const Mint& b) { return a -= b; }
    friend Mint operator*(Mint a, const Mint& b) { return a *= b; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        string s;
        cin >> n >> s;

        vector<vector<vector<Mint>>> dp(4, vector<vector<Mint>>(n + 1, vector<Mint>(n + 1, 0)));
        dp[0][0][0] = 1;

        for (int idx = 0; idx < n; idx++) {
            char c = s[idx];
            auto ndp = dp;

            for (int k = 0; k <= 3; k++) {
                for (int bal = 0; bal <= n; bal++) {
                    for (int len = 0; len <= n; len++) {
                        Mint cur = dp[k][bal][len];
                        if (cur.v == 0) continue;

                        if (len + 1 > n) continue;

                        if (c == '(') {
                            int nbal = bal + 1;
                            if (nbal <= n) {
                                int nk = k;
                                if (k == 1 || k == 2) nk = k + 1;
                                ndp[nk][nbal][len + 1] += cur;
                            }
                        } else { // ')'
                            if (bal > 0) {
                                int nbal = bal - 1;
                                int nk = k;
                                if (k == 0) nk = 1;
                                ndp[nk][nbal][len + 1] += cur;
                            }
                        }
                    }
                }
            }

            dp.swap(ndp);
        }

        Mint ans = 0;
        for (int len = 0; len <= n; len++) {
            long long coef = len - 2;
            ans += dp[3][0][len] * Mint(coef);
        }
        cout << ans.v << '\n';
    }
    return 0;
}
