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

struct Edge{
    int u,v,w;
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    if(n <= 1){
        cout << 0 << "\n";
        return 0;
    }

    vector<Edge> edges;
    edges.reserve(k);
    for(int i=0;i<k;i++){
        int a,b,d;
        cin >> a >> b >> d;
        edges.push_back({a,b,d});
    }

    sort(edges.begin(), edges.end(), [](const Edge& A, const Edge& B){
        return A.w < B.w;
    });

    DSU dsu(n);
    int taken = 0;
    int maxUsed = 0;

    for(const auto &e : edges){
        if(dsu.unite(e.u, e.v)){
            maxUsed = max(maxUsed, e.w);
            taken++;
            if(taken == n-1) break;
        }
    }

    cout << maxUsed << "\n";
    return 0;
}
