#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx = 0, size = 0;
    char buf[BUFSIZE];

    inline char read() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    inline int nextInt() {
        char c;
        do { c = read(); } while (c <= ' ' && c);
        int x = 0;
        while (c > ' ') {
            x = x * 10 + (c - '0');
            c = read();
        }
        return x;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FastScanner fs;
    int t = fs.nextInt();

    // buffer output lớn cho nhanh
    string out;
    out.reserve(1 << 22);

    while (t--) {
        int n = fs.nextInt();
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = fs.nextInt();

        vector<int> lg(n + 1);
        lg[1] = 0;
        for (int i = 2; i <= n; i++) lg[i] = lg[i >> 1] + 1;

        int K = lg[n] + 1;
        vector<vector<int>> st(K);
        st[0] = a;
        for (int k = 1; k < K; k++) {
            int len = 1 << k;
            int size = n - len + 1;
            st[k].resize(size);
            int half = len >> 1;
            for (int i = 0; i < size; i++) {
                st[k][i] = min(st[k - 1][i], st[k - 1][i + half]);
            }
        }

        int q = fs.nextInt();
        for (int _ = 0; _ < q; _++) {
            int l = fs.nextInt();
            int r = fs.nextInt();
            int len = r - l + 1;
            int k = lg[len];
            int ans = min(st[k][l], st[k][r - (1 << k) + 1]);
            out.append(to_string(ans));
            out.push_back('\n');
        }
    }

    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
