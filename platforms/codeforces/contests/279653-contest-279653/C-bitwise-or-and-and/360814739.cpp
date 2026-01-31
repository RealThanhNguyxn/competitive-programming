#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> t, lz;
    static constexpr int ALL = (1u << 30) - 1; // identity for AND over 30 bits

    SegTree(int n_) : n(n_) {
        t.assign(4 * n, 0);   // initial array is all zeros -> AND is 0
        lz.assign(4 * n, 0);  // pending OR
    }

    inline void apply(int p, int v) {
        t[p] |= v;
        lz[p] |= v;
    }

    inline void push(int p) {
        if (lz[p] != 0) {
            apply(p << 1, lz[p]);
            apply(p << 1 | 1, lz[p]);
            lz[p] = 0;
        }
    }

    void range_or(int ql, int qr, int v) { range_or(1, 0, n, ql, qr, v); }

    void range_or(int p, int l, int r, int ql, int qr, int v) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) {
            apply(p, v);
            return;
        }
        push(p);
        int m = (l + r) >> 1;
        range_or(p << 1, l, m, ql, qr, v);
        range_or(p << 1 | 1, m, r, ql, qr, v);
        t[p] = t[p << 1] & t[p << 1 | 1];
    }

    int range_and(int ql, int qr) { return range_and(1, 0, n, ql, qr); }

    int range_and(int p, int l, int r, int ql, int qr) {
        if (qr <= l || r <= ql) return ALL;
        if (ql <= l && r <= qr) return t[p];
        push(p);
        int m = (l + r) >> 1;
        int left = range_and(p << 1, l, m, ql, qr);
        int right = range_and(p << 1 | 1, m, r, ql, qr);
        return left & right;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    SegTree st(n);

    while (m--) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r, v;
            cin >> l >> r >> v;
            st.range_or(l, r, v);
        } else {
            int l, r;
            cin >> l >> r;
            cout << st.range_and(l, r) << "\n";
        }
    }
    return 0;
}
