#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

struct SegTree {
    int n;
    vector<long long> sum, lz;

    SegTree(int n_) : n(n_) {
        sum.assign(4 * n, 0);
        lz.assign(4 * n, 1);
        build(1, 0, n);
    }

    void build(int p, int l, int r) {
        lz[p] = 1;
        if (r - l == 1) {
            sum[p] = 1; // initial array filled with ones
            return;
        }
        int m = (l + r) >> 1;
        build(p << 1, l, m);
        build(p << 1 | 1, m, r);
        sum[p] = (sum[p << 1] + sum[p << 1 | 1]) % MOD;
    }

    void apply_mul(int p, long long v) {
        sum[p] = (sum[p] * v) % MOD;
        lz[p] = (lz[p] * v) % MOD;
    }

    void push(int p) {
        if (lz[p] != 1) {
            apply_mul(p << 1, lz[p]);
            apply_mul(p << 1 | 1, lz[p]);
            lz[p] = 1;
        }
    }

    void range_mul(int ql, int qr, long long v) { range_mul(1, 0, n, ql, qr, v); }

    void range_mul(int p, int l, int r, int ql, int qr, long long v) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) {
            apply_mul(p, v);
            return;
        }
        push(p);
        int m = (l + r) >> 1;
        range_mul(p << 1, l, m, ql, qr, v);
        range_mul(p << 1 | 1, m, r, ql, qr, v);
        sum[p] = (sum[p << 1] + sum[p << 1 | 1]) % MOD;
    }

    long long range_sum(int ql, int qr) { return range_sum(1, 0, n, ql, qr); }

    long long range_sum(int p, int l, int r, int ql, int qr) {
        if (qr <= l || r <= ql) return 0;
        if (ql <= l && r <= qr) return sum[p];
        push(p);
        int m = (l + r) >> 1;
        long long left = range_sum(p << 1, l, m, ql, qr);
        long long right = range_sum(p << 1 | 1, m, r, ql, qr);
        return (left + right) % MOD;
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
            st.range_mul(l, r, v % MOD);
        } else {
            int l, r;
            cin >> l >> r;
            cout << st.range_sum(l, r) << "\n";
        }
    }
    return 0;
}
