#include <bits/stdc++.h>
using namespace std;

static const int LOG = 18 + 1; // enough for n <= 1e5

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<pair<int,int>> edges(m);
    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        edges[i] = {u, v};
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (int u = 1; u <= n; ++u) {
        sort(adj[u].begin(), adj[u].end());
    }

    vector<int> s(n + 1);
    for (int i = 1; i <= n; ++i) cin >> s[i];

    if (s[1] != 1) {
        cout << "impossible\n";
        return 0;
    }

    auto has_edge = [&](int u, int v) -> bool {
        return binary_search(adj[u].begin(), adj[u].end(), v);
    };

    // Check whether S is a valid undirected DFS preorder, and build parent[].
    vector<int> parent(n + 1, 0);
    vector<int> unvis_deg(n + 1);
    vector<char> vis(n + 1, false);

    for (int u = 1; u <= n; ++u) unvis_deg[u] = (int)adj[u].size();

    vector<int> st;
    st.push_back(1);
    vis[1] = true;
    for (int v : adj[1]) unvis_deg[v]--;

    for (int i = 2; i <= n; ++i) {
        int x = s[i];
        if (vis[x]) {
            cout << "impossible\n";
            return 0;
        }

        while (true) {
            if (st.empty()) {
                cout << "impossible\n";
                return 0;
            }
            int u = st.back();
            if (has_edge(u, x)) break;

            // Can't backtrack from u if it still has an unvisited neighbor.
            if (unvis_deg[u] > 0) {
                cout << "impossible\n";
                return 0;
            }
            st.pop_back();
        }

        parent[x] = st.back();
        st.push_back(x);
        vis[x] = true;
        for (int v : adj[x]) unvis_deg[v]--;
    }

    // Build children in preorder order.
    vector<vector<int>> children(n + 1);
    for (int i = 2; i <= n; ++i) {
        children[parent[s[i]]].push_back(s[i]);
    }

    // child_idx[c] = index of c among its parent's children (0-based).
    vector<int> child_idx(n + 1, -1);
    for (int u = 1; u <= n; ++u) {
        for (int i = 0; i < (int)children[u].size(); ++i) {
            child_idx[children[u][i]] = i;
        }
    }

    // Iterative DFS on the tree to get tin/tout/depth and binary lifting table.
    vector<int> tin(n + 1), tout(n + 1), depth(n + 1, 0);
    vector<array<int, LOG>> up(n + 1);
    for (int v = 1; v <= n; ++v) up[v].fill(0);

    int timer = 0;
    vector<pair<int,int>> dfs; // (u, state), state 0=enter, 1=exit
    dfs.push_back({1, 0});

    while (!dfs.empty()) {
        auto [u, state] = dfs.back();
        dfs.pop_back();

        if (state == 0) {
            tin[u] = ++timer;
            up[u][0] = parent[u];
            for (int j = 1; j < LOG; ++j) {
                up[u][j] = up[up[u][j - 1]][j - 1];
            }

            dfs.push_back({u, 1});
            for (int i = (int)children[u].size() - 1; i >= 0; --i) {
                int v = children[u][i];
                depth[v] = depth[u] + 1;
                dfs.push_back({v, 0});
            }
        } else {
            tout[u] = timer;
        }
    }

    auto is_ancestor = [&](int a, int b) -> bool {
        return tin[a] <= tin[b] && tout[b] <= tout[a];
    };

    auto jump_up = [&](int v, int steps) -> int {
        for (int j = 0; j < LOG; ++j) {
            if (steps & (1 << j)) v = up[v][j];
        }
        return v;
    };

    vector<int> ans(m);

    for (int i = 0; i < m; ++i) {
        int u = edges[i].first;
        int v = edges[i].second;

        int a, b; // a ancestor of b
        if (is_ancestor(u, v)) {
            a = u; b = v;
        } else if (is_ancestor(v, u)) {
            a = v; b = u;
        } else {
            // Non-tree edge between different DFS branches: impossible.
            cout << "impossible\n";
            return 0;
        }

        int c; // child of a whose subtree contains b
        bool direct_child = (parent[b] == a);
        if (direct_child) {
            c = b;
        } else {
            c = jump_up(b, depth[b] - depth[a] - 1);
        }

        int k = (int)children[a].size();
        int idx = child_idx[c]; // 0-based

        // Earlier child subtree => larger weight.
        // Direct tree edge gets +1 inside its block.
        ans[i] = 2 * (k - 1 - idx) + 1 + (direct_child ? 1 : 0);
    }

    for (int i = 0; i < m; ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';

    return 0;
}