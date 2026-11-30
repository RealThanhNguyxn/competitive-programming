#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1'000'000'007;

static inline int addmod(int a, int b) {
    a += b;
    if (a >= MOD) a -= MOD;
    return a;
}

static inline int mulmod(long long a, long long b) {
    return (int)(a * b % MOD);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;

        vector<vector<int>> g(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            --u; --v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        vector<int> b(k);
        for (int i = 0; i < k; i++) cin >> b[i];

        auto get_idx = [&](int x) -> int {
            for (int i = 0; i < k; i++) if (b[i] == x) return i;
            return -1;
        };

        int FULL = 1 << k;

        // val[mask] = XOR of b[i] for bits set in mask
        vector<int> val(FULL, 0);
        for (int m = 1; m < FULL; m++) {
            int lb = m & -m;
            int i = __builtin_ctz(lb);
            val[m] = val[m ^ lb] ^ b[i];
        }

        // build parent + order (postorder) iteratively
        vector<int> parent(n, -1), order;
        order.reserve(n);
        vector<int> st;
        st.reserve(n);
        st.push_back(0);
        parent[0] = 0;

        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            order.push_back(v);
            for (int u : g[v]) {
                if (u == parent[v]) continue;
                if (parent[u] != -1) continue;
                parent[u] = v;
                st.push_back(u);
            }
        }
        reverse(order.begin(), order.end());

        // subtree xor of a[]
        vector<int> subxor(n, 0);
        for (int v : order) {
            int x = a[v];
            for (int u : g[v]) {
                if (u == parent[v]) continue;
                x ^= subxor[u];
            }
            subxor[v] = x;
        }

        // dp[v][mask]: parity-mask of closed components' labels inside subtree v
        vector<array<int, 16>> dp(n);
        for (int i = 0; i < n; i++) dp[i].fill(0);

        for (int v : order) {
            array<int, 16> cur{};
            cur.fill(0);
            cur[0] = 1; // no closed components yet

            for (int u : g[v]) {
                if (u == parent[v]) continue;

                array<int, 16> nxt{};
                nxt.fill(0);

                for (int mv = 0; mv < FULL; mv++) if (cur[mv]) {
                    for (int mu = 0; mu < FULL; mu++) if (dp[u][mu]) {
                        int ways = mulmod(cur[mv], dp[u][mu]);

                        // keep edge (v,u): merge open components
                        nxt[mv ^ mu] = addmod(nxt[mv ^ mu], ways);

                        // cut edge (v,u): close u's open component if its XOR is in B
                        int xu = subxor[u] ^ val[mu];
                        int idx = get_idx(xu);
                        if (idx != -1) {
                            int nm = mv ^ mu ^ (1 << idx);
                            nxt[nm] = addmod(nxt[nm], ways);
                        }
                    }
                }
                cur = nxt;
            }

            dp[v] = cur;
        }

        // root's open component must also be closable (its XOR in B)
        int ans = 0;
        for (int m = 0; m < FULL; m++) {
            int xroot = subxor[0] ^ val[m];
            if (get_idx(xroot) != -1) {
                ans = addmod(ans, dp[0][m]);
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
