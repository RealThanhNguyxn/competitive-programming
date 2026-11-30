#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<long long> lazy; // -1 means "no assignment pending"

    SegTree(int n_) : n(n_), lazy(4 * n_, -1) {}

    void push(int v) {
        if (lazy[v] == -1) return;
        lazy[v * 2] = lazy[v];
        lazy[v * 2 + 1] = lazy[v];
        lazy[v] = -1;
    }

    void assign_range(int v, int tl, int tr, int l, int r, long long val) {
        if (l >= tr || r <= tl) return;
        if (l <= tl && tr <= r) {
            lazy[v] = val;
            return;
        }
        push(v);
        int tm = (tl + tr) / 2;
        assign_range(v * 2, tl, tm, l, r, val);
        assign_range(v * 2 + 1, tm, tr, l, r, val);
    }

    long long get_point(int v, int tl, int tr, int pos) {
        if (lazy[v] != -1) return lazy[v];
        if (tr - tl == 1) return 0; // never assigned => initial 0
        int tm = (tl + tr) / 2;
        if (pos < tm) return get_point(v * 2, tl, tm, pos);
        return get_point(v * 2 + 1, tm, tr, pos);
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
            st.assign_range(1, 0, n, l, r, v);
        } else {
            int i;
            cin >> i;
            cout << st.get_point(1, 0, n, i) << "\n";
        }
    }
    return 0;
}
