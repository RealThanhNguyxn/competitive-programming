#include <bits/stdc++.h>
using namespace std;

struct DSUParity {
    int n;
    vector<int> parent, sz, par; // par[v] = color(v) xor color(parent[v])

    DSUParity(int n_) : n(n_), parent(n_), sz(n_, 1), par(n_, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    pair<int,int> findp(int v) {
        int x = v;
        vector<int> nodes;
        vector<int> edges;

        while (parent[x] != x) {
            nodes.push_back(x);
            edges.push_back(par[x]);
            x = parent[x];
        }
        int root = x;

        int cur = 0;
        for (int i = (int)nodes.size() - 1; i >= 0; --i) {
            cur ^= edges[i];
            parent[nodes[i]] = root;
            par[nodes[i]] = cur; // now par[node] = color(node) xor color(root)
        }

        return {root, cur}; // color(v) xor color(root)
    }

    void unite_diff(int x, int y) {
        auto [rx, px] = findp(x);
        auto [ry, py] = findp(y);
        if (rx == ry) return;

        if (sz[rx] > sz[ry]) {
            swap(rx, ry);
            swap(px, py);
        }
        parent[rx] = ry;
        // want color(x) xor color(y) = 1
        // => color(rx) xor color(ry) = px xor py xor 1
        par[rx] = px ^ py ^ 1;
        sz[ry] += sz[rx];
    }

    bool same_color(int x, int y) {
        auto [rx, px] = findp(x);
        auto [ry, py] = findp(y);
        // in this problem, x and y are guaranteed in same component for query type 1
        return (rx == ry) && ((px ^ py) == 0);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    DSUParity dsu(n);
    long long shift = 0;

    for (int i = 0; i < m; i++) {
        int type;
        long long a, b;
        cin >> type >> a >> b;

        int x = (int)((a + shift) % n);
        int y = (int)((b + shift) % n);

        if (type == 0) {
            dsu.unite_diff(x, y);
        } else {
            if (dsu.same_color(x, y)) {
                cout << "YES\n";
                shift = (shift + 1) % n;
            } else {
                cout << "NO\n";
            }
        }
    }
    return 0;
}
