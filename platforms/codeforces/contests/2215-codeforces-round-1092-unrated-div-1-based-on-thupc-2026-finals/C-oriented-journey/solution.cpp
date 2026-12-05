#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void Neri() {
    int n;
    ll s;
    cin >> n >> s;

    s--; // encode s-1 into bits of nodes 2..n
    vector<int> bit(n + 1, 0);
    for (int i = 2; i <= n; i++) {
        bit[i] = (s >> (i - 2)) & 1LL;
    }

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        if (u == -1 || v == -1) return;

        int a = min(u, v), b = max(u, v);

        if (bit[a] == bit[b]) {
            // black: smaller -> larger
            cout << a << ' ' << b << endl;
        } else {
            // red: larger -> smaller
            cout << b << ' ' << a << endl;
        }
    }
}

void Mashiro() {
    int n;
    cin >> n;

    vector<vector<pair<int,int>>> g(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;

        // red iff directed from larger to smaller
        int diff = (u > v);
        g[u].push_back({v, diff});
        g[v].push_back({u, diff});
    }

    vector<int> bit(n + 1, 0);

    function<void(int,int)> dfs = [&](int u, int p) {
        for (auto [v, diff] : g[u]) {
            if (v == p) continue;
            bit[v] = bit[u] ^ diff;
            dfs(v, u);
        }
    };

    dfs(1, 0);

    ll s = 0;
    for (int i = 2; i <= n; i++) {
        if (bit[i]) s |= (1LL << (i - 2));
    }

    cout << (s + 1) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t, q;
    cin >> t >> q;

    while (t--) {
        if (q == 1) Neri();
        else Mashiro();
    }
    return 0;
}