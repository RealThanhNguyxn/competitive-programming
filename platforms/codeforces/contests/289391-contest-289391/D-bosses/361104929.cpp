#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent;
    vector<int> dist; // dist[x] = distance from x to parent[x]

    DSU(int n) : parent(n + 1), dist(n + 1, 0) {
        for (int i = 1; i <= n; i++) parent[i] = i;
    }

    // Returns {root, distance from x to root}, iterative to avoid deep recursion
    pair<int,int> find_with_dist(int x) {
        int cur = x;
        int acc = 0;
        vector<int> nodes;
        vector<int> acc_before;

        while (parent[cur] != cur) {
            nodes.push_back(cur);
            acc_before.push_back(acc);
            acc += dist[cur];
            cur = parent[cur];
        }
        int root = cur;
        int total = acc;

        for (int i = 0; i < (int)nodes.size(); i++) {
            int v = nodes[i];
            parent[v] = root;
            dist[v] = total - acc_before[i]; // distance v -> root
        }
        return {root, total};
    }

    // Given a and b are bosses (roots): make a subordinate of b
    void link_root(int a, int b) {
        parent[a] = b;
        dist[a] = 1;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    DSU dsu(n);

    while (m--) {
        int type;
        cin >> type;
        if (type == 1) {
            int a, b;
            cin >> a >> b;
            dsu.link_root(a, b);
        } else {
            int c;
            cin >> c;
            auto res = dsu.find_with_dist(c);
            cout << res.second << "\n";
        }
    }
    return 0;
}
