#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx, size;
    char buf[BUFSIZE];
    FastScanner() : idx(0), size(0) {}
    inline char read() {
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
        do { c = read(); if (!c) return false; } while (c <= ' ');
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

static inline int clampi(int x, int lo, int hi) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FastScanner fs;
    int n, k;
    fs.readInt(n);
    fs.readInt(k);

    int base = 1;
    while (base < n) base <<= 1;

    const int INF = 1000000000;
    int N = 2 * base;

    vector<int> lo(N, 0), hi(N, INF);

    auto apply = [&](int v, int L2, int U2) {
        lo[v] = clampi(lo[v], L2, U2);
        hi[v] = clampi(hi[v], L2, U2);
    };

    auto push = [&](int v) {
        // push tag at v to children
        apply(v << 1, lo[v], hi[v]);
        apply(v << 1 | 1, lo[v], hi[v]);
        lo[v] = 0;
        hi[v] = INF;
    };

    // recursive update on implicit tree [tl, tr)
    function<void(int,int,int,int,int,int,int)> update =
        [&](int v, int tl, int tr, int l, int r, int L2, int U2) {
            if (r <= tl || tr <= l) return;
            if (l <= tl && tr <= r) {
                apply(v, L2, U2);
                return;
            }
            push(v);
            int tm = (tl + tr) >> 1;
            update(v << 1, tl, tm, l, r, L2, U2);
            update(v << 1 | 1, tm, tr, l, r, L2, U2);
        };

    for (int i = 0; i < k; i++) {
        int t, l, r, h;
        fs.readInt(t);
        fs.readInt(l);
        fs.readInt(r);
        fs.readInt(h);

        int L2, U2;
        if (t == 1) {        // add: a[i] = max(a[i], h)
            L2 = h; U2 = INF;
        } else {             // remove: a[i] = min(a[i], h)
            L2 = 0; U2 = h;
        }
        // input range is inclusive [l, r]
        update(1, 0, base, l, r + 1, L2, U2);
    }

    vector<int> ans(n, 0);

    // iterative DFS to push all tags to leaves
    struct Node { int v, tl, tr; };
    vector<Node> st;
    st.reserve(2 * base);
    st.push_back({1, 0, base});

    while (!st.empty()) {
        auto [v, tl, tr] = st.back();
        st.pop_back();
        if (tr - tl == 1) {
            if (tl < n) ans[tl] = lo[v];
            continue;
        }
        push(v);
        int tm = (tl + tr) >> 1;
        st.push_back({v << 1 | 1, tm, tr});
        st.push_back({v << 1, tl, tm});
    }

    // fast output
    string out;
    out.reserve((size_t)n * 8);
    for (int i = 0; i < n; i++) {
        int x = ans[i];
        char tmp[16];
        int len = 0;
        if (x == 0) tmp[len++] = '0';
        else {
            char s[16];
            int p = 0;
            while (x > 0) { s[p++] = char('0' + x % 10); x /= 10; }
            while (p--) tmp[len++] = s[p];
        }
        tmp[len++] = '\n';
        out.append(tmp, tmp + len);
    }
    cout << out;
    return 0;
}
