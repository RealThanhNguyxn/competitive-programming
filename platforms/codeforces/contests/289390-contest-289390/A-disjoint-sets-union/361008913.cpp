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

    bool readWord(string &s) {
        int c = read();
        while (c <= ' ' && c != EOF) c = read();
        if (c == EOF) return false;
        s.clear();
        while (c > ' ') {
            s.push_back((char)c);
            c = read();
        }
        return true;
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

struct DSU {
    vector<int> p, r;
    DSU(int n = 0) { init(n); }
    void init(int n) {
        p.resize(n + 1);
        r.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) p[i] = i;
    }
    int find(int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) ++r[a];
    }
    bool same(int a, int b) { return find(a) == find(b); }
};

int main() {
    FastScanner fs;
    int n, m;
    fs.readInt(n); fs.readInt(m);

    DSU dsu(n);
    string op;
    string out;
    out.reserve((size_t)m * 4);

    for (int i = 0; i < m; ++i) {
        fs.readWord(op);
        int u, v;
        fs.readInt(u); fs.readInt(v);
        if (op[0] == 'u') { // "union"
            dsu.unite(u, v);
        } else { // "get"
            out += (dsu.same(u, v) ? "YES\n" : "NO\n");
        }
    }

    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
