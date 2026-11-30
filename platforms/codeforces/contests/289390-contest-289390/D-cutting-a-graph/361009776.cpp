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
    vector<int> p, sz;
    DSU(int n = 0) { init(n); }
    void init(int n) {
        p.resize(n + 1);
        sz.assign(n + 1, 1);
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
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
    }
    bool same(int a, int b) { return find(a) == find(b); }
};

struct Op {
    bool isAsk;
    int u, v;
};

int main() {
    FastScanner fs;
    int n, m, k;
    if (!fs.readInt(n)) return 0;
    fs.readInt(m);
    fs.readInt(k);

    // Các cạnh ban đầu không cần dùng (vì cuối cùng đồ thị rỗng, và mỗi cạnh bị cut đúng 1 lần)
    for (int i = 0; i < m; ++i) {
        int u, v;
        fs.readInt(u); fs.readInt(v);
    }

    vector<Op> ops;
    ops.reserve(k);

    for (int i = 0; i < k; ++i) {
        string t;
        int u, v;
        fs.readWord(t);
        fs.readInt(u); fs.readInt(v);
        if (t[0] == 'a') ops.push_back({true, u, v});   // ask
        else ops.push_back({false, u, v});              // cut
    }

    DSU dsu(n);
    vector<string> ans;
    ans.reserve(k);

    // xử lý ngược
    for (int i = k - 1; i >= 0; --i) {
        if (ops[i].isAsk) {
            ans.push_back(dsu.same(ops[i].u, ops[i].v) ? "YES\n" : "NO\n");
        } else {
            dsu.unite(ops[i].u, ops[i].v); // reverse of cut = add edge
        }
    }

    // in ngược lại để đúng thứ tự ban đầu
    string out;
    out.reserve(ans.size() * 4);
    for (int i = (int)ans.size() - 1; i >= 0; --i) out += ans[i];
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
