#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<long long> mx, lazy;

    SegTree(int n_) : n(n_), mx(4 * n_, 0), lazy(4 * n_, 0) {}

    void apply(int v, long long add) {
        mx[v] += add;
        lazy[v] += add;
    }

    void push(int v) {
        if (lazy[v] != 0) {
            apply(v << 1, lazy[v]);
            apply(v << 1 | 1, lazy[v]);
            lazy[v] = 0;
        }
    }

    void range_add(int v, int tl, int tr, int l, int r, long long add) {
        if (l >= tr || r <= tl) return;
        if (l <= tl && tr <= r) {
            apply(v, add);
            return;
        }
        push(v);
        int tm = (tl + tr) >> 1;
        range_add(v << 1, tl, tm, l, r, add);
        range_add(v << 1 | 1, tm, tr, l, r, add);
        mx[v] = max(mx[v << 1], mx[v << 1 | 1]);
    }

    // find minimal index j >= l such that a[j] >= x, or -1
    int first_ge(int v, int tl, int tr, int l, long long x) {
        if (tr <= l) return -1;
        if (mx[v] < x) return -1;
        if (tr - tl == 1) return tl;
        push(v);
        int tm = (tl + tr) >> 1;
        int res = first_ge(v << 1, tl, tm, l, x);
        if (res != -1) return res;
        return first_ge(v << 1 | 1, tm, tr, l, x);
    }

    void range_add(int l, int r, long long add) { range_add(1, 0, n, l, r, add); }
    int first_ge(int l, long long x) { return first_ge(1, 0, n, l, x); }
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
            st.range_add(l, r, v);
        } else {
            long long x;
            int l;
            cin >> x >> l;
            cout << st.first_ge(l, x) << "\n";
        }
    }
    return 0;
}
