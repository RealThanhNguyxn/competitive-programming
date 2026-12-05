#include <bits/stdc++.h>
using namespace std;

using ll = long long;
static const ll INF = (ll)4e18;

struct DSU {
    int n;
    vector<int> p, sz;
    int comp;
    DSU(int n_=0){ init(n_); }
    void init(int n_){
        n = n_;
        p.resize(n+1);
        sz.assign(n+1, 1);
        comp = n;
        for(int i=1;i<=n;i++) p[i]=i;
    }
    int get(int x){
        while(p[x]!=x){
            p[x]=p[p[x]];
            x=p[x];
        }
        return x;
    }
    bool unite(int a,int b){
        a=get(a); b=get(b);
        if(a==b) return false;
        if(sz[a]<sz[b]) swap(a,b);
        p[b]=a;
        sz[a]+=sz[b];
        comp--;
        return true;
    }
};

struct Graph {
    int N;
    vector<int> head, to, nxt, eid;
    int ptr;
    void init(int nV, int nE){
        N=nV;
        head.assign(N+1, -1);
        to.resize(2*nE);
        nxt.resize(2*nE);
        eid.resize(2*nE);
        ptr=0;
    }
    inline void addEdge(int u,int v,int id){
        to[ptr]=v; eid[ptr]=id; nxt[ptr]=head[u]; head[u]=ptr++;
    }
};

static int get_cycles(const vector<int>& p){
    int n=(int)p.size();
    vector<char> used(n,0);
    int cnt=0;
    for(int i=0;i<n;i++){
        if(used[i]) continue;
        int j=i;
        while(!used[j]){
            used[j]=1;
            j=p[j];
        }
        cnt++;
    }
    return cnt;
}

static ll solve_zero_special(int n, int N, const Graph& g,
                            const vector<int>& U, const vector<int>& V, const vector<int>& W){
    vector<int> parent(N+1,0), parentEdge(N+1,0), depth(N+1,0);
    vector<char> used(N+1,0);
    int extra_edge = -1;

    auto dfs = [&](int start){
        vector<int> st, it;
        st.reserve(N); it.reserve(N);
        st.push_back(start);
        it.push_back(g.head[start]);
        used[start]=1;
        parent[start]=0;
        parentEdge[start]=0;

        while(!st.empty()){
            int v = st.back();
            int &e = it.back();
            if(e==-1){
                st.pop_back(); it.pop_back();
                continue;
            }
            int cur=e; e=g.nxt[cur];
            int to=g.to[cur];
            int idx=g.eid[cur];

            if(to==parent[v]) continue;
            if(used[to]){
                extra_edge = idx;
                continue;
            }
            used[to]=1;
            parent[to]=v;
            parentEdge[to]=idx;
            depth[to]=depth[v]+1;
            st.push_back(to);
            it.push_back(g.head[to]);
        }
    };

    if(!used[N]) dfs(N);
    if(!used[1]) dfs(1);
    // in this case, there is exactly one cycle edge
    // extra_edge must exist
    parent[1]=N;
    parentEdge[1]=extra_edge;

    int sign=1;
    vector<int> perm(n,0);
    for(int v=1; v<=n; v++){
        int par=parent[v];
        int idx=parentEdge[v];
        perm[idx-1]=v-1;
        if(v>par) sign=-sign;
    }
    int cyc=get_cycles(perm);
    if(((n-cyc)&1)) sign=-sign;

    ll ans=INF;
    int best_idx=extra_edge;
    if(sign==1) ans=min(ans, (ll)W[extra_edge]);

    int v=U[extra_edge], u=V[extra_edge];
    if(depth[v] < depth[u]) swap(u,v);

    int prev=u;
    while(v!=u){
        int par=parent[v];
        int idx=parentEdge[v];

        sign=-sign;
        if(v>par) sign=-sign;
        if(v>prev) sign=-sign;

        if(sign==1) ans=min(ans, (ll)W[idx]);
        if(W[idx] < W[best_idx]) best_idx=idx;

        prev=v;
        v=par;
    }

    ll mn_other=INF;
    for(int i=1;i<=n;i++){
        if(i!=best_idx) mn_other=min(mn_other, (ll)W[i]);
    }
    ans=min(ans, mn_other + (ll)W[best_idx]);
    return ans;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T; cin >> T;
    while(T--){
        int n; cin >> n;
        int N = n+1;

        vector<int> U(n+1), V(n+1), W(n+1);
        ll min1=INF, min2=INF;
        for(int i=1;i<=n;i++){
            int l,r,a; cin >> l >> r >> a;
            U[i]=l;
            V[i]=r+1;
            W[i]=a;
            if((ll)a < min1){ min2=min1; min1=a; }
            else if((ll)a < min2){ min2=a; }
        }
        ll sum2 = (min2>=INF/2 ? INF : min1+min2);

        Graph g; g.init(N, n);
        for(int i=1;i<=n;i++){
            g.addEdge(U[i], V[i], i);
            g.addEdge(V[i], U[i], i);
        }

        vector<int> ids(n);
        iota(ids.begin(), ids.end(), 1);
        sort(ids.begin(), ids.end(), [&](int a,int b){
            return W[a] > W[b];
        });

        DSU dsu(N);
        ll removed_cost = 0;
        for(int id: ids){
            if(!dsu.unite(U[id], V[id])) removed_cost += (ll)W[id];
        }

        if(dsu.comp > 1){
            if(dsu.comp > 2){
                cout << removed_cost << "\n";
                continue;
            }
            int rootComp = dsu.get(N);
            int cnt_other=0, max_other=0;
            for(int v=1; v<=N; v++){
                if(dsu.get(v)!=rootComp){
                    cnt_other++;
                    max_other=max(max_other, v);
                }
            }
            if(cnt_other < max_other){
                cout << removed_cost << "\n";
                continue;
            }
            cout << solve_zero_special(n, N, g, U, V, W) << "\n";
            continue;
        }

        vector<int> parent(N+1,0), parentEdge(N+1,0), depth(N+1,0), weightToPar(N+1,0);
        vector<int> order; order.reserve(N);

        {
            vector<int> st, it;
            st.reserve(N); it.reserve(N);
            st.push_back(N);
            it.push_back(g.head[N]);
            parent[N]=0; parentEdge[N]=0; depth[N]=0;
            order.push_back(N);

            while(!st.empty()){
                int v=st.back();
                int &e=it.back();
                if(e==-1){
                    st.pop_back(); it.pop_back();
                    continue;
                }
                int cur=e; e=g.nxt[cur];
                int to=g.to[cur];
                int idx=g.eid[cur];
                if(to==parent[v]) continue;
                parent[to]=v;
                parentEdge[to]=idx;
                weightToPar[to]=W[idx];
                depth[to]=depth[v]+1;
                st.push_back(to);
                it.push_back(g.head[to]);
                order.push_back(to);
            }
        }

        int sign=1;
        vector<int> perm(n,0);
        for(int v=1; v<=n; v++){
            int par=parent[v];
            int idx=parentEdge[v];
            perm[idx-1]=v-1;
            if(v>par) sign=-sign;
        }
        int cyc=get_cycles(perm);
        if(((n-cyc)&1)) sign=-sign;

        if(sign==1){
            cout << 0 << "\n";
            continue;
        }

        vector<int> sz(N+1,1), mx(N+1);
        for(int v=1; v<=N; v++) mx[v]=v;
        for(int i=(int)order.size()-1; i>0; i--){
            int v=order[i];
            int p=parent[v];
            sz[p]+=sz[v];
            mx[p]=max(mx[p], mx[v]);
        }

        ll bestOne=INF;
        for(int v=1; v<N; v++){
            if(sz[v] < mx[v]) bestOne=min(bestOne, (ll)weightToPar[v]);
        }
        cout << min(bestOne, sum2) << "\n";
    }
    return 0;
}
