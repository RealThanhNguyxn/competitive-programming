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

struct DSUParity {
    vector<int> p, sz, par; // par[x] = parity from x to parent (0 same, 1 different)

    DSUParity(int n = 0) { init(n); }

    void init(int n) {
        p.resize(n + 1);
        sz.assign(n + 1, 1);
        par.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) p[i] = i;
    }

    pair<int,int> findp(int x) {
        int v = x;
        int px = 0;

        // store path and parity-from-x-to-node
        static vector<int> path;
        static vector<int> pref;
        path.clear(); pref.clear();

        while (p[v] != v) {
            path.push_back(v);
            pref.push_back(px);
            px ^= par[v];
            v = p[v];
        }
        int root = v;
        int parity_x_root = px;

        // compress
        for (int i = 0; i < (int)path.size(); ++i) {
            int node = path[i];
            p[node] = root;
            par[node] = parity_x_root ^ pref[i]; // parity(node -> root)
        }
        return {root, parity_x_root};
    }

    // add constraint: u and v must have different colors
    // returns false if contradiction (graph becomes non-bipartite)
    bool addEdge(int u, int v) {
        auto [ru, pu] = findp(u);
        auto [rv, pv] = findp(v);

        if (ru == rv) {
            return ((pu ^ pv) == 1);
        }

        // union by size
        if (sz[ru] < sz[rv]) {
            swap(ru, rv);
            swap(pu, pv);
        }
        // attach rv under ru
        p[rv] = ru;
        par[rv] = pu ^ pv ^ 1; // parity(rv -> ru)
        sz[ru] += sz[rv];
        return true;
    }
};

int main() {
    FastScanner fs;
    int n, m;
    if (!fs.readInt(n)) return 0;
    fs.readInt(m);

    DSUParity dsu(n);

    for (int i = 1; i <= m; ++i) {
        int a, b;
        fs.readInt(a); fs.readInt(b);
        if (!dsu.addEdge(a, b)) {
            cout << i << "\n";
            return 0;
        }
    }

    cout << -1 << "\n";
    return 0;
}
