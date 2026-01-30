#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<long long> lazy; // add value for whole segment

    SegTree(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        lazy.assign(2 * n, 0);
    }

    void add(int l, int r, long long v, int x, int lx, int rx) {
        if (rx <= l || r <= lx) return;
        if (l <= lx && rx <= r) {
            lazy[x] += v;
            return;
        }
        int m = (lx + rx) >> 1;
        add(l, r, v, 2 * x + 1, lx, m);
        add(l, r, v, 2 * x + 2, m, rx);
    }

    void add(int l, int r, long long v) {
        add(l, r, v, 0, 0, n);
    }

    long long get(int i, int x, int lx, int rx) const {
        if (rx - lx == 1) return lazy[x];
        int m = (lx + rx) >> 1;
        if (i < m) return lazy[x] + get(i, 2 * x + 1, lx, m);
        return lazy[x] + get(i, 2 * x + 2, m, rx);
    }

    long long get(int i) const {
        return get(i, 0, 0, n);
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
            st.add(l, r, v);
        } else {
            int i;
            cin >> i;
            cout << st.get(i) << "\n";
        }
    }
    return 0;
}
