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

int main() {
    FastScanner fs;
    int n, m;
    fs.readInt(n); fs.readInt(m);

    vector<long long> a(n), b(m);
    for (int i = 0; i < n; ++i) fs.readInt(a[i]);
    for (int i = 0; i < m; ++i) fs.readInt(b[i]);

    string out;
    out.reserve((size_t)(n + m) * 12);

    int i = 0, j = 0;
    while (i < n && j < m) {
        long long v;
        if (a[i] <= b[j]) v = a[i++]; else v = b[j++];
        out += to_string(v);
        out += ' ';
    }
    while (i < n) {
        out += to_string(a[i++]);
        out += ' ';
    }
    while (j < m) {
        out += to_string(b[j++]);
        out += ' ';
    }
    if (!out.empty()) out.back() = '\n';

    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
