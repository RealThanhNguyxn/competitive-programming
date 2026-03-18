#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int> color(n, -1);
    int ans = 0;

    for (int s = 0; s < n; ++s) {
        if (color[s] != -1) continue;

        queue<int> q;
        q.push(s);
        color[s] = 0;

        int cnt[2] = {0, 0};
        bool bip = true;

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            cnt[color[v]]++;

            for (int u : g[v]) {
                if (color[u] == -1) {
                    color[u] = color[v] ^ 1;
                    q.push(u);
                } else if (color[u] == color[v]) {
                    bip = false;
                }
            }
        }

        if (bip) ans += max(cnt[0], cnt[1]);
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}