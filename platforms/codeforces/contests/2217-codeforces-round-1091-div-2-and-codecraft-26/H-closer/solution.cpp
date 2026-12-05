#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        int N = 2 * n;

        vector<ll> w(n + 1);
        for (int i = 1; i <= n; i++) cin >> w[i];

        vector<int> a(N + 1), occ1(n + 1, 0), occ2(n + 1, 0);
        for (int i = 1; i <= N; i++) {
            cin >> a[i];
            int c = a[i];
            if (occ1[c] == 0) occ1[c] = i;
            else occ2[c] = i;
        }

        vector<vector<int>> g(N + 1);
        for (int i = 0; i < N - 1; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        // Root the tree at 1, iterative DFS to avoid recursion depth issues.
        vector<int> parent(N + 1, 0), order;
        order.reserve(N);
        vector<int> st = {1};
        parent[1] = -1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            order.push_back(u);
            for (int v : g[u]) {
                if (v == parent[u]) continue;
                parent[v] = u;
                st.push_back(v);
            }
        }
        parent[1] = 0;

        // DP arrays
        vector<ll> best(N + 1, 0), sum(N + 1, 0);
        vector<ll> stay(N + 1, 0);      // f[u][u]
        vector<ll> takePar(N + 1, 0);   // f[u][parent[u]]
        vector<ll> lift(N + 1, 0);      // for v != 1: f[parent[v]][v]

        for (int it = N - 1; it >= 0; it--) {
            int u = order[it];

            sum[u] = 0;
            for (int v : g[u]) {
                if (v == parent[u]) continue;
                sum[u] += best[v];
            }

            auto calc_state = [&](int from, ll delta) -> ll {
                int color = a[from];
                ll ans = sum[u] + delta;

                int other = occ1[color] ^ occ2[color] ^ from;
                ll bonus = LLONG_MIN / 4;

                // Case 1: the other copy is already a child of u.
                if (parent[other] == u) {
                    int t = other;
                    bonus = stay[t] - best[t] + w[color];
                }
                // Case 2: the other copy is a grandchild of u through child mid.
                else {
                    int mid = parent[other];
                    if (mid != 0 && parent[mid] == u && mid != from) {
                        bonus = lift[other] - best[mid] + w[color];
                    }
                }

                if (bonus > 0) ans += bonus;
                return ans;
            };

            // Badge at u stays at u.
            stay[u] = calc_state(u, 0);

            // Badge from parent moves to u.
            if (parent[u] != 0) {
                takePar[u] = calc_state(parent[u], 0);
            }

            // Badge from child v moves to u.
            ll curBest = stay[u];
            for (int v : g[u]) {
                if (v == parent[u]) continue;
                lift[v] = calc_state(v, takePar[v] - best[v]);
                curBest = max(curBest, lift[v]);
            }

            best[u] = curBest;
        }

        cout << best[1] << '\n';
    }

    return 0;
}