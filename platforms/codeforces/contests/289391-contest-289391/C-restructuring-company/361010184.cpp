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

struct DSU {
    vector<int> p, sz;
    DSU(int n = 0) { init(n); }
    void init(int n) {
        p.resize(n + 1);
        sz.assign(n + 1, 1);
        for (int i = 1; i <= n; ++i) p[i] = i;
    }
    int find(int x) {
        int r = x;
        while (p[r] != r) r = p[r];
        while (p[x] != x) {
            int px = p[x];
            p[x] = r;
            x = px;
        }
        return r;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
    }
    bool same(int a, int b) { return find(a) == find(b); }
};

int main() {
    FastScanner fs;
    int n, q;
    if (!fs.readInt(n)) return 0;
    fs.readInt(q);

    DSU dsu(n);

    // DSU "next" để skip các vị trí đã được xử lý trong union đoạn
    vector<int> nxt(n + 2);
    for (int i = 1; i <= n + 1; ++i) nxt[i] = i;

    auto getNext = [&](int v) {
        int r = v;
        while (nxt[r] != r) r = nxt[r];
        while (nxt[v] != v) {
            int pv = nxt[v];
            nxt[v] = r;
            v = pv;
        }
        return r;
    };

    string out;
    out.reserve((size_t)q * 4);

    for (int i = 0; i < q; ++i) {
        int type, x, y;
        fs.readInt(type);
        fs.readInt(x);
        fs.readInt(y);

        if (type == 1) {
            dsu.unite(x, y);
        } else if (type == 2) {
            if (x > y) swap(x, y);
            int cur = getNext(x);
            while (cur < y) {
                dsu.unite(cur, cur + 1);
                nxt[cur] = cur + 1;        // đánh dấu cur đã "nối" với cur+1
                cur = getNext(cur);        // nhảy tới vị trí chưa xử lý tiếp theo
            }
        } else { // type == 3
            out += (dsu.same(x, y) ? "YES\n" : "NO\n");
        }
    }

    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
