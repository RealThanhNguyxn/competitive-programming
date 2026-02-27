#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static constexpr size_t BUFSIZE = 1 << 20;
    int idx = 0, size = 0;
    char buf[BUFSIZE];

    inline char readChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    template <class T>
    bool readInt(T &out) {
        char c;
        do {
            c = readChar();
            if (!c) return false;
        } while (c <= ' ');

        T sign = 1;
        if (c == '-') {
            sign = -1;
            c = readChar();
        }
        T val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = readChar();
        }
        out = val * sign;
        return true;
    }

    bool readString(string &s) {
        char c;
        do {
            c = readChar();
            if (!c) return false;
        } while (c <= ' ');
        s.clear();
        while (c > ' ') {
            s.push_back(c);
            c = readChar();
        }
        return true;
    }
};

struct DSU {
    vector<int> p, sz;
    DSU() {}
    DSU(int n) { init(n); }
    void init(int n) {
        p.resize(n);
        sz.assign(n, 1);
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FastScanner fs;
    int t;
    fs.readInt(t);

    while (t--) {
        int n, m;
        fs.readInt(n); fs.readInt(m);

        // w: (n-1) x m, v: n x (m-1)
        vector<long long> w((long long)(n - 1) * m);
        vector<long long> v((long long)n * (m - 1));

        auto W = [&](int i, int j) -> long long& { // 1-based: i in [1..n-1], j in [1..m]
            return w[(long long)(i - 1) * m + (j - 1)];
        };
        auto V = [&](int i, int j) -> long long& { // 1-based: i in [1..n], j in [1..m-1]
            return v[(long long)(i - 1) * (m - 1) + (j - 1)];
        };

        for (int i = 1; i <= n - 1; i++)
            for (int j = 1; j <= m; j++)
                fs.readInt(W(i, j));

        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m - 1; j++)
                fs.readInt(V(i, j));

        int rows = n - 1, cols = m - 1;
        int cells = rows * cols; // (n-1)*(m-1)

        auto id = [&](int i, int j) -> int { // cell (i,j) with 1<=i<=rows,1<=j<=cols; else 0 (outside)
            if (i < 1 || i > rows || j < 1 || j > cols) return 0;
            return (i - 1) * cols + (j - 1) + 1; // 1..cells
        };

        vector<long long> cellVal(cells + 1, 0);
        for (int i = 1; i <= rows; i++) {
            for (int j = 1; j <= cols; j++) {
                // s_{i,j} = w_{i,j} - w_{i,j+1} + v_{i,j} - v_{i+1,j}
                cellVal[id(i, j)] = W(i, j) - W(i, j + 1) + V(i, j) - V(i + 1, j);
            }
        }

        DSU dsu(cells + 1); // 0..cells

        // Read p: (n-1) lines, each m chars. If p[i][j]=='0' => vertical edge blocked => union left/right cells
        for (int i = 1; i <= n - 1; i++) {
            string s;
            fs.readString(s);
            // ensure length m (sometimes might have no spaces; CF guarantees)
            for (int j = 1; j <= m; j++) {
                if (s[j - 1] == '0') {
                    dsu.unite(id(i, j - 1), id(i, j));
                }
            }
        }

        // Read q: n lines, each (m-1) chars. If q[i][j]=='0' => horizontal edge blocked => union up/down cells
        for (int i = 1; i <= n; i++) {
            string s;
            fs.readString(s);
            for (int j = 1; j <= m - 1; j++) {
                if (s[j - 1] == '0') {
                    dsu.unite(id(i - 1, j), id(i, j));
                }
            }
        }

        vector<long long> compSum(cells + 1, 0);
        for (int x = 1; x <= cells; x++) compSum[dsu.find(x)] += cellVal[x];

        int root0 = dsu.find(0);
        long long ans = 0;
        for (int x = 1; x <= cells; x++) {
            if (dsu.find(x) == x && x != root0) {
                ans += max(compSum[x], 0LL);
            }
        }

        cout << ans << '\n';
    }
    return 0;
}