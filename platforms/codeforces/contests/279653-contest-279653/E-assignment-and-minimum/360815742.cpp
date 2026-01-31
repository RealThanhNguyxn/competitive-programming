#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<long long> mn, lazy;
    vector<char> has;

    SegTree(int n_) : n(n_) {
        mn.assign(4 * n, 0);        // initial zeros => min is 0
        lazy.assign(4 * n, 0);
        has.assign(4 * n, 0);
    }

    inline void apply(int p, long long v) {
        mn[p] = v;
        lazy[p] = v;
        has[p] = 1;
    }

    inline void push(int p) {
        if (!has[p]) return;
        apply(p << 1, lazy[p]);
        apply(p << 1 | 1, lazy[p]);
        has[p] = 0;
    }

    void range_set(int ql, int qr, long long v) { range_set(1, 0, n, ql, qr, v); }

    void range_set(int p, int l, int r, int ql, int qr, long long v) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) {
            apply(p, v);
            return;
        }
        push(p);
        int m = (l + r) >> 1;
        range_set(p << 1, l, m, ql, qr, v);
        range_set(p << 1 | 1, m, r, ql, qr, v);
        mn[p] = min(mn[p << 1], mn[p << 1 | 1]);
    }

    long long range_min(int ql, int qr) { return range_min(1, 0, n, ql, qr); }

    long long range_min(int p, int l, int r, int ql, int qr) {
        if (qr <= l || r <= ql) return (long long)4e18; // +INF for min
        if (ql <= l && r <= qr) return mn[p];
        push(p);
        int m = (l + r) >> 1;
        return min(range_min(p << 1, l, m, ql, qr),
                   range_min(p << 1 | 1, m, r, ql, qr));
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
            int l, r;
            long long v;
            cin >> l >> r >> v;
            st.range_set(l, r, v);
        } else {
            int l, r;
            cin >> l >> r;
            cout << st.range_min(l, r) << "\n";
        }
    }
    return 0;
}
