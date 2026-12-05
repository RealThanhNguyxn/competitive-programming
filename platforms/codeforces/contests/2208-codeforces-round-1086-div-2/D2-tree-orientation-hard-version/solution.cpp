#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p;
    DSU(int n = 0) { init(n); }
    void init(int n) {
        p.resize(n + 1);
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) {
        return p[x] == x ? x : p[x] = find(p[x]);
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) p[a] = b;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        vector<string> e(n + 1);
        vector<int> cnt(n + 1), id(n + 1);
        for (int i = 1; i <= n; ++i) {
            cin >> e[i];
            id[i] = i;
            cnt[i] = 0;
            for (char c : e[i]) cnt[i] += (c == '1');
        }

        sort(id.begin() + 1, id.end(), [&](int a, int b) {
            return cnt[a] > cnt[b];
        });

        vector<pair<int,int>> edges;
        vector<char> used(n + 1, 0);

        // Greedy reconstruction from the editorial.
        bool ok = true;
        for (int u = 1; u <= n && ok; ++u) {
            fill(used.begin(), used.end(), 0);
            used[u] = 1;

            for (int k = 1; k <= n; ++k) {
                int v = id[k];
                if (!used[v] && e[u][v - 1] == '1') {
                    edges.push_back({u, v});
                    if ((int)edges.size() >= n) {
                        ok = false;
                        break;
                    }
                    for (int w = 1; w <= n; ++w) {
                        if (e[v][w - 1] == '1') used[w] = 1;
                    }
                }
            }
        }

        if (!ok || (int)edges.size() != n - 1) {
            cout << "No\n";
            continue;
        }

        DSU dsu(n);
        vector<vector<int>> g(n + 1);
        for (auto [u, v] : edges) {
            dsu.unite(u, v);
            g[u].push_back(v);
        }

        for (int i = 2; i <= n; ++i) {
            if (dsu.find(i) != dsu.find(1)) ok = false;
        }

        if (!ok) {
            cout << "No\n";
            continue;
        }

        // Full verification: recompute reachability on the constructed tree.
        vector<char> vis(n + 1, 0);
        for (int s = 1; s <= n && ok; ++s) {
            fill(vis.begin(), vis.end(), 0);
            stack<int> st;
            st.push(s);

            while (!st.empty()) {
                int u = st.top();
                st.pop();
                if (vis[u]) continue;
                vis[u] = 1;
                for (int v : g[u]) {
                    if (!vis[v]) st.push(v);
                }
            }

            for (int v = 1; v <= n; ++v) {
                if ((vis[v] ? '1' : '0') != e[s][v - 1]) {
                    ok = false;
                    break;
                }
            }
        }

        if (!ok) {
            cout << "No\n";
            continue;
        }

        cout << "Yes\n";
        for (auto [u, v] : edges) {
            cout << u << ' ' << v << '\n';
        }
    }

    return 0;
}