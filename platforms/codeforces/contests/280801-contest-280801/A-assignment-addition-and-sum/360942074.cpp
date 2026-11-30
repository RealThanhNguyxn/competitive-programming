#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<long long> sum, addVal, setVal;
    vector<char> hasSet;

    SegTree(int n_) : n(n_), sum(4*n_, 0), addVal(4*n_, 0), setVal(4*n_, 0), hasSet(4*n_, 0) {}

    void apply_set(int v, int tl, int tr, long long x) {
        sum[v] = (tr - tl) * x;
        hasSet[v] = 1;
        setVal[v] = x;
        addVal[v] = 0;
    }

    void apply_add(int v, int tl, int tr, long long x) {
        sum[v] += (tr - tl) * x;
        if (hasSet[v]) setVal[v] += x;
        else addVal[v] += x;
    }

    void push(int v, int tl, int tr) {
        if (tr - tl == 1) return;
        int tm = (tl + tr) >> 1;

        if (hasSet[v]) {
            apply_set(v<<1, tl, tm, setVal[v]);
            apply_set(v<<1|1, tm, tr, setVal[v]);
            hasSet[v] = 0;
        }
        if (addVal[v] != 0) {
            apply_add(v<<1, tl, tm, addVal[v]);
            apply_add(v<<1|1, tm, tr, addVal[v]);
            addVal[v] = 0;
        }
    }

    void range_set(int v, int tl, int tr, int l, int r, long long x) {
        if (l >= tr || r <= tl) return;
        if (l <= tl && tr <= r) {
            apply_set(v, tl, tr, x);
            return;
        }
        push(v, tl, tr);
        int tm = (tl + tr) >> 1;
        range_set(v<<1, tl, tm, l, r, x);
        range_set(v<<1|1, tm, tr, l, r, x);
        sum[v] = sum[v<<1] + sum[v<<1|1];
    }

    void range_add(int v, int tl, int tr, int l, int r, long long x) {
        if (l >= tr || r <= tl) return;
        if (l <= tl && tr <= r) {
            apply_add(v, tl, tr, x);
            return;
        }
        push(v, tl, tr);
        int tm = (tl + tr) >> 1;
        range_add(v<<1, tl, tm, l, r, x);
        range_add(v<<1|1, tm, tr, l, r, x);
        sum[v] = sum[v<<1] + sum[v<<1|1];
    }

    long long range_sum(int v, int tl, int tr, int l, int r) {
        if (l >= tr || r <= tl) return 0;
        if (l <= tl && tr <= r) return sum[v];
        push(v, tl, tr);
        int tm = (tl + tr) >> 1;
        return range_sum(v<<1, tl, tm, l, r) + range_sum(v<<1|1, tm, tr, l, r);
    }

    void range_set(int l, int r, long long x) { range_set(1, 0, n, l, r, x); }
    void range_add(int l, int r, long long x) { range_add(1, 0, n, l, r, x); }
    long long range_sum(int l, int r) { return range_sum(1, 0, n, l, r); }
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
            int l, r; long long v;
            cin >> l >> r >> v;
            st.range_set(l, r, v);
        } else if (type == 2) {
            int l, r; long long v;
            cin >> l >> r >> v;
            st.range_add(l, r, v);
        } else {
            int l, r;
            cin >> l >> r;
            cout << st.range_sum(l, r) << "\n";
        }
    }
    return 0;
}
