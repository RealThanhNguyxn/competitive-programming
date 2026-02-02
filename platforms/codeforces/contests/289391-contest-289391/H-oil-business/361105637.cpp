#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, r;
    DSU(int n=0){ init(n); }
    void init(int n){
        p.resize(n+1);
        r.assign(n+1, 0);
        for(int i=1;i<=n;i++) p[i]=i;
    }
    int find(int x){
        while(p[x]!=x){
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    bool unite(int a,int b){
        a = find(a); b = find(b);
        if(a==b) return false;
        if(r[a] < r[b]) swap(a,b);
        p[b] = a;
        if(r[a] == r[b]) r[a]++;
        return true;
    }
};

struct Edge {
    int u, v, idx;
    long long c;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long s;
    cin >> n >> m >> s;

    vector<Edge> edges(m);
    long long total = 0;
    for(int i=0;i<m;i++){
        int u,v;
        long long c;
        cin >> u >> v >> c;
        edges[i] = {u,v,i+1,c};
        total += c;
    }

    long long need = total - s; // must keep edges with total cost >= need

    // 1) maximum spanning tree by cost c
    vector<int> inTree(m+1, 0), keepExtra(m+1, 0);

    vector<Edge> sorted = edges;
    sort(sorted.begin(), sorted.end(), [](const Edge& a, const Edge& b){
        if(a.c != b.c) return a.c > b.c;
        return a.idx < b.idx;
    });

    DSU dsu(n);
    long long saved = 0;
    int taken = 0;

    for (const auto &e : sorted) {
        if (dsu.unite(e.u, e.v)) {
            inTree[e.idx] = 1;
            saved += e.c;
            taken++;
            if (taken == n - 1) break;
        }
    }

    // 2) if not enough saved, keep extra largest-cost non-tree edges
    if (saved < need) {
        vector<Edge> nonTree;
        nonTree.reserve(m - (n - 1));
        for (const auto &e : edges) {
            if (!inTree[e.idx]) nonTree.push_back(e);
        }
        sort(nonTree.begin(), nonTree.end(), [](const Edge& a, const Edge& b){
            if(a.c != b.c) return a.c > b.c;
            return a.idx < b.idx;
        });

        for (const auto &e : nonTree) {
            if (saved >= need) break;
            keepExtra[e.idx] = 1;
            saved += e.c;
        }
    }

    // 3) delete all edges not kept (not in tree and not extra-kept)
    vector<int> deleted;
    deleted.reserve(m);
    for (const auto &e : edges) {
        if (!inTree[e.idx] && !keepExtra[e.idx]) deleted.push_back(e.idx);
    }

    sort(deleted.begin(), deleted.end());
    cout << (int)deleted.size() << "\n";
    for (int i = 0; i < (int)deleted.size(); i++) {
        if (i) cout << ' ';
        cout << deleted[i];
    }
    cout << "\n";
    return 0;
}
