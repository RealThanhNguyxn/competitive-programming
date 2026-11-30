#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx = 0, size = 0;
    unsigned char buf[BUFSIZE];

    inline int read() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return EOF;
        }
        return buf[idx++];
    }

    template <class T>
    bool readInt(T &out) {
        int c = read();
        while (c <= ' ' && c != EOF) c = read();
        if (c == EOF) return false;

        long long sign = 1;
        if (c == '-') { sign = -1; c = read(); }

        long long val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = read();
        }
        out = (T)(val * sign);
        return true;
    }
};

struct DSURollback {
    struct Change {
        int a, b;
        int sz_a;
    };

    int n;
    vector<int> p, sz;
    vector<Change> st;
    int comps;

    DSURollback(int n = 0) { init(n); }

    void init(int n_) {
        n = n_;
        p.resize(n + 1);
        sz.assign(n + 1, 1);
        st.clear();
        st.reserve(1 << 20);
        for (int i = 1; i <= n; ++i) p[i] = i;
        comps = n;
    }

    int find(int x) {
        while (p[x] != x) x = p[x];
        return x;
    }

    int snapshot() const { return (int)st.size(); }

    void rollback(int snap) {
        while ((int)st.size() > snap) {
            auto ch = st.back();
            st.pop_back();
            if (ch.a == -1) continue; // was "no-op"
            p[ch.b] = ch.b;
            sz[ch.a] = ch.sz_a;
            comps++;
        }
    }

    void unite(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) {
            st.push_back({-1, -1, 0});
            return;
        }
        if (sz[u] < sz[v]) swap(u, v);
        st.push_back({u, v, sz[u]});
        p[v] = u;
        sz[u] += sz[v];
        comps--;
    }
};

struct Edge { int u, v; };
struct Query { int l, r, idx; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FastScanner fs;
    int n, m;
    if (!fs.readInt(n)) return 0;
    fs.readInt(m);

    vector<Edge> e(m + 1);
    for (int i = 1; i <= m; ++i) {
        fs.readInt(e[i].u);
        fs.readInt(e[i].v);
    }

    int k;
    fs.readInt(k);
    vector<int> ans(k);

    int B = (int)sqrt(m) + 1;
    int numBlocks = (m + B - 1) / B;
    vector<vector<Query>> buckets(numBlocks);

    for (int i = 0; i < k; ++i) {
        int l, r;
        fs.readInt(l); fs.readInt(r);
        int bid = (l - 1) / B;
        buckets[bid].push_back({l, r, i});
    }

    DSURollback dsu(n);

    for (int bid = 0; bid < numBlocks; ++bid) {
        auto &qs = buckets[bid];
        if (qs.empty()) continue;

        int L0 = bid * B + 1;
        int R0 = min(m, (bid + 1) * B);

        sort(qs.begin(), qs.end(), [](const Query &x, const Query &y) {
            return x.r < y.r;
        });

        dsu.init(n);
        int curR = R0;

        for (const auto &q : qs) {
            while (curR < q.r) {
                ++curR;
                dsu.unite(e[curR].u, e[curR].v); // permanent (right side of block)
            }

            int snap = dsu.snapshot();
            int end = min(q.r, R0);
            for (int i = q.l; i <= end; ++i) {
                dsu.unite(e[i].u, e[i].v); // temporary (inside block)
            }

            ans[q.idx] = dsu.comps;
            dsu.rollback(snap);
        }
    }

    string out;
    out.reserve((size_t)k * 8);
    for (int i = 0; i < k; ++i) {
        out += to_string(ans[i]);
        out += '\n';
    }
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
