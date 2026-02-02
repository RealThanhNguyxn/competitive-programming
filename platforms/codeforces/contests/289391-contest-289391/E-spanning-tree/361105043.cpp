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
            p[x]=p[p[x]];
            x=p[x];
        }
        return x;
    }
    bool unite(int a,int b){
        a=find(a); b=find(b);
        if(a==b) return false;
        if(r[a]<r[b]) swap(a,b);
        p[b]=a;
        if(r[a]==r[b]) r[a]++;
        return true;
    }
};

struct Edge {
    int u,v,w;
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,m;
    cin >> n >> m;
    vector<Edge> edges;
    edges.reserve(m);

    for(int i=0;i<m;i++){
        int b,e,w;
        cin >> b >> e >> w;
        edges.push_back({b,e,w});
    }

    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b){
        return a.w < b.w;
    });

    DSU dsu(n);
    long long ans = 0;
    int taken = 0;

    for(const auto &ed: edges){
        if(dsu.unite(ed.u, ed.v)){
            ans += ed.w;
            taken++;
            if(taken == n-1) break;
        }
    }

    cout << ans << "\n";
    return 0;
}
