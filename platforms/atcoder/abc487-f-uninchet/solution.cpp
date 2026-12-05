#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<long long> c(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> c[i];
    }

    vector<int> parent(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);
    for (int i = 0; i < n; ++i) {
        int u = order[i];
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }

    vector<long long> dp0(n + 1, 0), dp1(n + 1, 0);
    vector<long long> diffs;

    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        long long base = 0;
        diffs.clear();

        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            base += dp1[v];
            diffs.push_back(dp0[v] - dp1[v]);
        }

        sort(diffs.begin(), diffs.end());

        long long best0 = base;
        long long best1 = base + c[u];
        long long pref = 0;

        for (int x = 1; x <= static_cast<int>(diffs.size()); ++x) {
            pref += diffs[x - 1];
            long long ops0 = (x + k - 1) / k;
            long long ops1 = (x + k) / k;
            best0 = min(best0, base + pref + ops0 * c[u]);
            best1 = min(best1, base + pref + ops1 * c[u]);
        }

        dp0[u] = best0;
        dp1[u] = best1;
    }

    cout << dp0[1] << '\n';
    return 0;
}
