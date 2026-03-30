#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
constexpr int B = 21;

void solve() {
    int n, q;
    cin >> n >> q;

    vector<int> p(n);
    for (int i = 0; i < n; i++) cin >> p[i];

    // nxt[i] = first j > i such that p[j] < p[i], or n if none exists
    vector<int> nxt(n, n), st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && p[i] < p[st.back()]) {
            nxt[st.back()] = i;
            st.pop_back();
        }
        st.push_back(i);
    }

    // Build the next-smaller tree: parent of i is nxt[i]
    vector<vector<int>> children(n + 1);
    for (int i = 0; i < n; i++) {
        children[nxt[i]].push_back(i);
    }

    // up[v][k]: jump over consecutive edges with length < 2^k
    // par[v][k]: 2^k-th ancestor in the next-smaller tree
    vector<array<int, B>> up(n + 1), par(n + 1);
    vector<i64> sumLen(n + 1), sumSq(n + 1);

    for (int i = 0; i <= n; i++) {
        up[i].fill(n);
        par[i].fill(n);
    }

    auto dfs = [&](auto &&self, int u) -> void {
        for (int v : children[u]) {
            int d = u - v; // block length for node v

            for (int k = 0; k < B; k++) {
                up[v][k] = (d >= (1 << k)) ? v : up[u][k];
                if (k == 0) par[v][k] = u;
                else par[v][k] = par[par[v][k - 1]][k - 1];
            }

            sumLen[v] = sumLen[u] + d;
            sumSq[v] = sumSq[u] + 1LL * d * d;

            self(self, v);
        }
    };
    dfs(dfs, n);

    while (q--) {
        int l, r;
        cin >> l >> r;
        --l; // 0-indexed, r stays exclusive-like in formulas below

        // First block: [l, min(r, nxt[l]))
        i64 u = min(r, nxt[l]);
        i64 x = (u - l - 1) / 2;                  // first element is special
        i64 ans = x * (u - l - 1 - x);
        i64 pref = u - l;                        // processed length so far

        while (u < r) {
            int lg = (pref <= 1 ? 0 : 31 - __builtin_clz((int)pref));

            // Jump over all consecutive "small" blocks with length < 2^lg <= pref
            i64 v = up[u][lg];

            // Do not jump beyond the query boundary
            if (v > r) {
                v = u;
                for (int k = B - 1; k >= 0; k--) {
                    if (par[v][k] <= r) v = par[v][k];
                }
            }

            // Batched contribution of these small blocks
            i64 tot = sumLen[u] - sumLen[v];
            i64 sq  = sumSq[u] - sumSq[v];
            ans += pref * tot + (tot * tot - sq) / 2;
            pref += tot;
            u = v;

            // Process the next block explicitly (it is either large or the last one)
            if (u < r) {
                i64 len = min(r, nxt[u]) - u;
                i64 y = clamp((len - pref) / 2, 0LL, len);
                ans += (pref + y) * (len - y);

                pref += len;
                u = min(r, nxt[u]);
            }
        }

        cout << ans << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}