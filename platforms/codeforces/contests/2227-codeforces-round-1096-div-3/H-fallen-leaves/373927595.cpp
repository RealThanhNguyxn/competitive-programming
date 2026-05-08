#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<vector<int>> g(n + 1);

        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        vector<int> parent(n + 1, 0), order;
        order.reserve(n);

        int root = 1;
        parent[root] = -1;
        order.push_back(root);

        for (int i = 0; i < (int)order.size(); i++) {
            int v = order[i];
            for (int to : g[v]) {
                if (to == parent[v]) continue;
                parent[to] = v;
                order.push_back(to);
            }
        }

        vector<int> leafCnt(n + 1, 0);

        for (int i = n - 1; i >= 0; i--) {
            int v = order[i];

            if ((int)g[v].size() <= 1) {
                leafCnt[v] = 1;
            }

            for (int to : g[v]) {
                if (parent[to] == v) {
                    leafCnt[v] += leafCnt[to];
                }
            }
        }

        int totalLeaves = leafCnt[root];

        long long base = 0;
        for (int v = 1; v <= n; v++) {
            if (v == root) continue;
            if (leafCnt[v] % 2 == 1) {
                base++;
            }
        }

        if (totalLeaves % 2 == 0) {
            cout << base << '\n';
            continue;
        }

        vector<int> delta(n + 1, 0);

        for (int i = 1; i < n; i++) {
            int v = order[i];
            int p = leafCnt[v] % 2;

            if (p == 1) {
                delta[v] = delta[parent[v]] - 1;
            } else {
                delta[v] = delta[parent[v]] + 1;
            }
        }

        long long ans = LLONG_MAX;

        for (int v = 1; v <= n; v++) {
            if ((int)g[v].size() <= 1) {
                ans = min(ans, base + delta[v]);
            }
        }

        cout << ans << '\n';
    }

    return 0;
}