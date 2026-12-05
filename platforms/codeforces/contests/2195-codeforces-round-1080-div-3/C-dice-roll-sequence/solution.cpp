#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int INF = 1e9;

    // Build adjacency list for a standard die where opposite faces sum to 7
    vector<vector<int>> adj(7);
    for (int u = 1; u <= 6; u++) {
        for (int v = 1; v <= 6; v++) {
            if (v == u) continue;
            if (v == 7 - u) continue; // opposite
            adj[u].push_back(v);      // adjacent
        }
    }

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];

        vector<int> dp(7, INF), ndp(7, INF);

        for (int v = 1; v <= 6; v++) dp[v] = (a[1] != v);

        for (int i = 2; i <= n; i++) {
            fill(ndp.begin(), ndp.end(), INF);
            for (int u = 1; u <= 6; u++) {
                int cur = dp[u];
                if (cur >= INF) continue;
                for (int v : adj[u]) {
                    ndp[v] = min(ndp[v], cur + (a[i] != v));
                }
            }
            dp.swap(ndp);
        }

        int ans = INF;
        for (int v = 1; v <= 6; v++) ans = min(ans, dp[v]);
        cout << ans << "\n";
    }
    return 0;
}
