#include <bits/stdc++.h>
using namespace std;

struct DSU {
    int n, comps;
    vector<int> p, sz;
    DSU(int n=0){ init(n); }
    void init(int n_) {
        n = n_;
        comps = n;
        p.resize(n+1);
        sz.assign(n+1, 1);
        for (int i = 1; i <= n; i++) p[i] = i;
    }
    int find(int x){
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    bool unite(int a, int b){
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a,b);
        p[b] = a;
        sz[a] += sz[b];
        comps--;
        return true;
    }
};

struct Edge {
    int u, v;
    long long w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<Edge> e(m);
    for (int i = 0; i < m; i++) cin >> e[i].u >> e[i].v >> e[i].w;

    if (m < n - 1) {
        cout << "NO\n";
        return 0;
    }

    sort(e.begin(), e.end(), [](const Edge& a, const Edge& b){
        return a.w < b.w;
    });

    // Check if any spanning tree exists at all
    {
        DSU d(n);
        for (int i = 0; i < m; i++) d.unite(e[i].u, e[i].v);
        if (d.comps != 1) {
            cout << "NO\n";
            return 0;
        }
    }

    long long ans = (1LL<<62);

    for (int i = 0; i < m; i++) {
        // If remaining edges fewer than n-1, cannot connect
        if (m - i < n - 1) break;

        DSU d(n);
        for (int j = i; j < m; j++) {
            d.unite(e[j].u, e[j].v);
            if (d.comps == 1) {
                ans = min(ans, e[j].w - e[i].w);
                break;
            }
        }
        if (ans == 0) break; // can't do better than 0
    }

    cout << "YES\n" << ans << "\n";
    return 0;
}
