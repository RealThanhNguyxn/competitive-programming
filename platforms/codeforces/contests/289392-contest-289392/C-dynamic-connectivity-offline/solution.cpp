#include <bits/stdc++.h>
using namespace std;

struct DSURollback {
    vector<int> parent, sz;
    vector<pair<int,int>> stk; // (changed_node, old_size_of_root) or (-1,-1) if no-op
    int comps;

    DSURollback(int n=0) { init(n); }

    void init(int n) {
        parent.resize(n+1);
        sz.assign(n+1, 1);
        for (int i = 1; i <= n; i++) parent[i] = i;
        stk.clear();
        comps = n;
    }

    int find(int x) {
        while (parent[x] != x) x = parent[x];
        return x;
    }

    int snapshot() const {
        return (int)stk.size();
    }

    void rollback(int snap) {
        while ((int)stk.size() > snap) {
            auto [v, old_sz_root] = stk.back();
            stk.pop_back();
            if (v == -1) continue; // no-op union
            int root = parent[v];  // current parent is the root we attached to
            parent[v] = v;
            sz[root] = old_sz_root;
            comps++;
        }
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            stk.push_back({-1, -1});
            return;
        }
        if (sz[a] > sz[b]) swap(a, b);
        // attach a -> b
        stk.push_back({a, sz[b]});
        parent[a] = b;
        sz[b] += sz[a];
        comps--;
    }
};

struct Query {
    char type; // '+', '-', '?'
    int u, v;
};

static inline uint64_t edge_key(int u, int v) {
    if (u > v) swap(u, v);
    return (uint64_t)u << 32 | (uint64_t)v;
}

struct SegTree {
    int n;
    vector<vector<pair<int,int>>> bucket; // edges (u,v) stored at node

    SegTree(int n_=0) { init(n_); }

    void init(int n_) {
        n = n_;
        bucket.assign(4*n, {});
    }

    void add_interval(int idx, int l, int r, int ql, int qr, pair<int,int> e) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) {
            bucket[idx].push_back(e);
            return;
        }
        int mid = (l + r) >> 1;
        add_interval(idx<<1, l, mid, ql, qr, e);
        add_interval(idx<<1|1, mid, r, ql, qr, e);
    }

    void add_interval(int l, int r, pair<int,int> e) {
        if (l < r) add_interval(1, 0, n, l, r, e);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Query> qs(m);
    unordered_map<uint64_t, int> start_time;
    start_time.reserve((size_t)m * 2);
    start_time.max_load_factor(0.7f);

    // store intervals to add later: (l, r, u, v)
    struct Interval { int l, r, u, v; };
    vector<Interval> intervals;
    intervals.reserve(m);

    for (int i = 0; i < m; i++) {
        char tp;
        cin >> tp;
        if (tp == '?') {
            qs[i] = {tp, 0, 0};
        } else {
            int u, v;
            cin >> u >> v;
            qs[i] = {tp, u, v};
            uint64_t key = edge_key(u, v);

            if (tp == '+') {
                start_time[key] = i;
            } else { // '-'
                int st = start_time[key];
                start_time.erase(key);
                intervals.push_back({st, i, u, v});
            }
        }
    }

    // edges still active until end
    for (auto &kv : start_time) {
        uint64_t key = kv.first;
        int st = kv.second;
        int u = (int)(key >> 32);
        int v = (int)(key & 0xffffffffu);
        intervals.push_back({st, m, u, v});
    }

    SegTree seg(m);
    for (auto &it : intervals) {
        seg.add_interval(it.l, it.r, {it.u, it.v});
    }

    DSURollback dsu(n);
    vector<int> answers;
    answers.reserve(m);

    function<void(int,int,int)> dfs = [&](int idx, int l, int r) {
        int snap = dsu.snapshot();
        for (auto &e : seg.bucket[idx]) dsu.unite(e.first, e.second);

        if (r - l == 1) {
            if (qs[l].type == '?') answers.push_back(dsu.comps);
        } else {
            int mid = (l + r) >> 1;
            dfs(idx<<1, l, mid);
            dfs(idx<<1|1, mid, r);
        }

        dsu.rollback(snap);
    };

    if (m > 0) dfs(1, 0, m);

    for (int x : answers) cout << x << "\n";
    return 0;
}
