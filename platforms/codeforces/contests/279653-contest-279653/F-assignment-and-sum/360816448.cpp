#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<long long> sum, lazy;
    vector<char> has;

    SegTree(int n_) : n(n_) {
        sum.assign(4 * n, 0);   // initial zeros
        lazy.assign(4 * n, 0);
        has.assign(4 * n, 0);
    }

    inline void apply(int p, int l, int r, long long v) {
        sum[p] = v * (r - l);
        lazy[p] = v;
        has[p] = 1;
    }

    inline void push(int p, int l, int r) {
        if (!has[p] || r - l == 1) return;
        int m = (l + r) >> 1;
        apply(p << 1, l, m, lazy[p]);
        apply(p << 1 | 1, m, r, lazy[p]);
        has[p] = 0;
    }

    void range_set(int ql, int qr, long long v) { range_set(1, 0, n, ql, qr, v); }

    void range_set(int p, int l, int r, int ql, int qr, long long v) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) {
            apply(p, l, r, v);
            return;
        }
        push(p, l, r);
        int m = (l + r) >> 1;
        range_set(p << 1, l, m, ql, qr, v);
        range_set(p << 1 | 1, m, r, ql, qr, v);
        sum[p] = sum[p << 1] + sum[p << 1 | 1];
    }

    long long range_sum(int ql, int qr) { return range_sum(1, 0, n, ql, qr); }

    long long range_sum(int p, int l, int r, int ql, int qr) {
        if (qr <= l || r <= ql) return 0;
        if (ql <= l && r <= qr) return sum[p];
        push(p, l, r);
        int m = (l + r) >> 1;
        return range_sum(p << 1, l, m, ql, qr) +
               range_sum(p << 1 | 1, m, r, ql, qr);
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
            cout << st.range_sum(l, r) << "\n";
        }
    }
    return 0;
}
