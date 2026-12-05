#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;

struct Mint {
    int v;
    Mint(long long x = 0) {
        x %= MOD;
        if (x < 0) x += MOD;
        v = (int)x;
    }
    Mint& operator+=(const Mint& o) { v += o.v; if (v >= MOD) v -= MOD; return *this; }
    Mint& operator-=(const Mint& o) { v -= o.v; if (v < 0) v += MOD; return *this; }
    Mint& operator*=(const Mint& o) { v = (int)((long long)v * o.v % MOD); return *this; }
    friend Mint operator+(Mint a, const Mint& b) { return a += b; }
    friend Mint operator-(Mint a, const Mint& b) { return a -= b; }
    friend Mint operator*(Mint a, const Mint& b) { return a *= b; }

    static Mint powmod(Mint a, long long e) {
        Mint r = 1;
        while (e > 0) {
            if (e & 1) r *= a;
            a *= a;
            e >>= 1;
        }
        return r;
    }
    Mint inv() const { return powmod(*this, MOD - 2); }
};

static Mint pow_n_signed(int n, int exp) {
    if (exp >= 0) return Mint::powmod(Mint(n), exp);
    // trong bài này chỉ cần exp = -1
    // n^{-1} mod MOD
    return Mint(n).inv();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> g(n + 1);
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        vector<int> comp(n + 1, -1), parent(n + 1, 0), dp(n + 1, 1);
        vector<int> sizes;
        sizes.reserve(n);

        // DFS mỗi component, root là đỉnh lớn nhất trong component (duyệt v từ n xuống 1)
        for (int start = n; start >= 1; --start) {
            if (comp[start] != -1) continue;
            int cid = (int)sizes.size();
            sizes.push_back(0);

            // stack: (node, parent, state) state=0 enter, state=1 exit
            vector<tuple<int,int,int>> st;
            st.emplace_back(start, 0, 0);

            while (!st.empty()) {
                auto [v, p, state] = st.back();
                st.pop_back();

                if (state == 0) {
                    if (comp[v] != -1) continue;
                    comp[v] = cid;
                    parent[v] = p;
                    sizes[cid]++;

                    st.emplace_back(v, p, 1);
                    for (int to : g[v]) {
                        if (to == p) continue;
                        if (comp[to] == -1) st.emplace_back(to, v, 0);
                    }
                } else {
                    int sum = 1;
                    for (int to : g[v]) {
                        if (to == p) continue;
                        sum += dp[to];
                    }
                    dp[v] = sum;
                }
            }
        }

        int k = (int)sizes.size();
        int cn = comp[n];
        int cn1 = comp[n - 1];
        int S = sizes[cn];
        int S2 = sizes[cn1];

        Mint prod = 1;
        for (int s : sizes) prod *= Mint(s);

        Mint n_pow_k2 = pow_n_signed(n, k - 2);
        Mint TOT = prod * n_pow_k2;

        vector<Mint> ans(n + 1, Mint(0));

        if (cn == cn1) {
            // P(T) cố định = con trực tiếp của n trên đường n -> (n-1)
            int v = n - 1;
            while (parent[v] != n) v = parent[v];
            ans[v] = TOT;
        } else {
            Mint invS = Mint(S).inv();
            Mint invS2 = Mint(S2).inv();
            Mint n_pow_k3 = pow_n_signed(n, k - 3);

            Mint val_other = prod * n_pow_k3 * invS;
            Mint val_in_cn1 = prod * n_pow_k3 * Mint(S + S2) * invS * invS2;

            for (int v = 1; v <= n - 1; ++v) {
                if (comp[v] == cn) {
                    if (parent[v] == n) {
                        ans[v] = TOT * Mint(dp[v]) * invS;
                    }
                } else if (comp[v] == cn1) {
                    ans[v] = val_in_cn1;
                } else {
                    ans[v] = val_other;
                }
            }
        }

        for (int v = 1; v <= n - 1; ++v) {
            cout << ans[v].v << (v == n - 1 ? '\n' : ' ');
        }
    }
    return 0;
}
