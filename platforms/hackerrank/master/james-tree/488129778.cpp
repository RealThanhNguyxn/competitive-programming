#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 MOD = 1000000009LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<vector<pair<int, int64>>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        int64 w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    if (n == 1) {
        cout << 0 << "\n";
        return 0;
    }
    int64 fact = 1;
    for (int i = 2; i <= n; i++) fact = fact * i % MOD;
    vector<int64> inv(n + 2);
    inv[1] = 1;
    for (int i = 2; i <= n + 1; i++) inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
    vector<int64> coeff(n + 1);
    for (int h = 1; h <= n; h++) coeff[h] = 2 * fact % MOD * inv[h + 1] % MOD;

    int64 ans = 0;
    vector<int> parent(n + 1);
    vector<int> hop(n + 1);
    vector<int64> dist(n + 1);
    vector<int> stack;
    for (int a = 1; a <= n; a++) {
        fill(parent.begin(), parent.end(), -1);
        stack.clear();
        stack.push_back(a);
        parent[a] = a;
        hop[a] = 0;
        dist[a] = 0;
        size_t head = 0;
        while (head < stack.size()) {
            int u = stack[head++];
            for (auto [to, w] : adj[u]) {
                if (parent[to] != -1) continue;
                parent[to] = u;
                hop[to] = hop[u] + 1;
                dist[to] = dist[u] + w;
                stack.push_back(to);
            }
        }
        for (int b = a + 1; b <= n; b++) {
            ans = (ans + (dist[b] % MOD) * coeff[hop[b]]) % MOD;
        }
    }
    cout << ans % MOD << "\n";
    return 0;
}
