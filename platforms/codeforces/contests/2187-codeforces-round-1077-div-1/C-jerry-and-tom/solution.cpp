#include <bits/stdc++.h>
using namespace std;

static inline long long C2(long long x) { return x * (x - 1) / 2; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;

        vector<int> a(n);
        for (int i = 0; i < n - 1; i++) a[i] = i + 1;

        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            --u; --v;
            a[u] = max(a[u], v);
        }

        vector<vector<int>> g(n);
        for (int i = 0; i < n - 1; i++) g[a[i]].push_back(i);
        int root = n - 1;

        vector<int> dep(n, 0), parent(n, -1), order;
        order.reserve(n);
        vector<int> st;
        st.push_back(root);
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            order.push_back(u);
            for (int v : g[u]) {
                parent[v] = u;
                dep[v] = dep[u] + 1;
                st.push_back(v);
            }
        }

        vector<int> sz(n, 1);
        vector<map<int, int>*> mp(n, nullptr);
        long long ans = 0;

        for (int idx = n - 1; idx >= 0; --idx) {
            int u = order[idx];

            int heavy = -1;
            sz[u] = 1;
            for (int v : g[u]) {
                sz[u] += sz[v];
                if (heavy == -1 || mp[v]->size() > mp[heavy]->size()) heavy = v;
            }

            if (heavy == -1) {
                mp[u] = new map<int, int>();
            } else {
                mp[u] = mp[heavy];
                mp[heavy] = nullptr;
            }

            for (int v : g[u]) {
                if (v == heavy) continue;
                for (auto &kv : *mp[v]) {
                    int d = kv.first;
                    int f = kv.second;

                    long long have = 0;
                    auto it = mp[u]->find(d);
                    if (it != mp[u]->end()) have = it->second;

                    ans += 1LL * f * have * (d - dep[u]);
                    (*mp[u])[d] = (int)(have + f);
                }
                delete mp[v];
                mp[v] = nullptr;
            }

            (*mp[u])[dep[u]] += 1;
        }

        for (int u = 0; u < n; u++) {
            long long s = C2(sz[u]);
            for (int v : g[u]) s -= C2(sz[v]);
            ans -= 1LL * dep[u] * s;
        }

        vector<int> d = dep;
        sort(d.begin(), d.end());
        for (int i = 0; i < n; i++) ans += 1LL * d[i] * (n - i - 1);

        cout << ans << "\n";

        delete mp[root];
    }
    return 0;
}