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
        vector<string> s(n + 1);
        for (int i = 1; i <= n; i++) cin >> s[i];

        vector<pair<int,int>> edges;

        // Build the transitive reduction.
        for (int u = 1; u <= n; u++) {
            for (int v = 1; v <= n; v++) {
                if (u == v || s[u][v - 1] == '0') continue;

                bool direct = true;
                for (int w = 1; w <= n; w++) {
                    if (w == u || w == v) continue;
                    if (s[u][w - 1] == '1' && s[w][v - 1] == '1') {
                        direct = false;
                        break;
                    }
                }

                if (direct) edges.push_back({u, v});
            }
        }

        if ((int)edges.size() != n - 1) {
            cout << "No\n";
            continue;
        }

        // The underlying undirected graph must be a tree.
        DSU dsu(n);
        vector<vector<int>> g(n + 1);
        for (auto [u, v] : edges) {
            g[u].push_back(v);
            dsu.unite(u, v);  // undirected connectivity check
        }

        bool connected = true;
        for (int i = 2; i <= n; i++) {
            if (dsu.find(i) != dsu.find(1)) {
                connected = false;
                break;
            }
        }

        if (!connected) {
            cout << "No\n";
            continue;
        }

        // Verify reachability.
        bool ok = true;
        for (int src = 1; src <= n && ok; src++) {
            vector<int> vis(n + 1, 0);
            stack<int> st;
            st.push(src);
            vis[src] = 1;

            while (!st.empty()) {
                int u = st.top();
                st.pop();
                for (int v : g[u]) {
                    if (!vis[v]) {
                        vis[v] = 1;
                        st.push(v);
                    }
                }
            }

            for (int v = 1; v <= n; v++) {
                char got = vis[v] ? '1' : '0';
                if (got != s[src][v - 1]) {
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