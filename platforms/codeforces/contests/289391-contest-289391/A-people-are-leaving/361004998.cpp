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

    bool readOp(char &op) {
        int c = read();
        while (c <= ' ' && c != EOF) c = read();
        if (c == EOF) return false;
        op = (char)c;
        return true;
    }

    template <class T>
    bool readInt(T &out) {
        int c = read();
        while (c <= ' ' && c != EOF) c = read();
        if (c == EOF) return false;

        T sign = 1;
        if (c == '-') { sign = -1; c = read(); }

        T val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = read();
        }
        out = val * sign;
        return true;
    }
};

int main() {
    FastScanner fs;
    int n, m;
    if (!fs.readInt(n)) return 0;
    fs.readInt(m);

    vector<int> parent(n + 2);
    for (int i = 1; i <= n + 1; ++i) parent[i] = i;

    auto findp = [&](int x) {
        int r = x;
        while (parent[r] != r) r = parent[r];
        while (parent[x] != x) {
            int px = parent[x];
            parent[x] = r;
            x = px;
        }
        return r;
    };

    string out;
    out.reserve((size_t)m * 3);

    for (int i = 0; i < m; ++i) {
        char op;
        int x;
        fs.readOp(op);
        fs.readInt(x);

        if (op == '-') {
            parent[x] = findp(x + 1);
        } else { // '?'
            int ans = findp(x);
            if (ans == n + 1) out += "-1\n";
            else {
                out += to_string(ans);
                out += '\n';
            }
        }
    }

    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
