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

struct DSUExp {
    vector<int> p, sz;
    vector<long long> add;   // lazy add for root
    vector<long long> pot;   // pot[x] = exp[x] - exp[parent[x]]

    DSUExp(int n = 0) { init(n); }

    void init(int n) {
        p.resize(n + 1);
        sz.assign(n + 1, 1);
        add.assign(n + 1, 0);
        pot.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) p[i] = i;
    }

    int find(int x) {
        if (p[x] == x) return x;
        int par = p[x];
        int r = find(par);
        pot[x] += pot[par];
        p[x] = r;
        return r;
    }

    void join(int x, int y) {
        int rx = find(x);
        int ry = find(y);
        if (rx == ry) return;

        if (sz[rx] < sz[ry]) swap(rx, ry); // attach ry under rx
        // exp[ry] (as root) must remain = add[ry]
        // new exp[ry] = exp[rx] + pot[ry]  => pot[ry] = add[ry] - add[rx]
        p[ry] = rx;
        pot[ry] = add[ry] - add[rx];
        sz[rx] += sz[ry];
    }

    void addTeam(int x, long long v) {
        int r = find(x);
        add[r] += v;
    }

    long long getExp(int x) {
        int r = find(x);
        return add[r] + pot[x];
    }
};

int main() {
    FastScanner fs;
    int n, m;
    if (!fs.readInt(n)) return 0;
    fs.readInt(m);

    DSUExp dsu(n);

    string op;
    string out;
    out.reserve((size_t)m * 4);

    for (int i = 0; i < m; ++i) {
        fs.readWord(op);
        if (op[0] == 'j') {            // join
            int x, y;
            fs.readInt(x); fs.readInt(y);
            dsu.join(x, y);
        } else if (op[0] == 'a') {     // add
            int x; long long v;
            fs.readInt(x); fs.readInt(v);
            dsu.addTeam(x, v);
        } else {                        // get
            int x;
            fs.readInt(x);
            out += to_string(dsu.getExp(x));
            out += '\n';
        }
    }

    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
