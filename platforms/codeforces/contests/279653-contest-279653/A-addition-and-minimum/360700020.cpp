#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<long long> mn, lazy;

    SegTree(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        mn.assign(2 * n, 0);
        lazy.assign(2 * n, 0);
    }

    void apply(int x, long long v) {
        mn[x] += v;
        lazy[x] += v;
    }

    void push(int x) {
        if (lazy[x] != 0) {
            apply(x * 2 + 1, lazy[x]);
            apply(x * 2 + 2, lazy[x]);
            lazy[x] = 0;
        }
    }

    void add(int l, int r, long long v, int x, int lx, int rx) {
        if (rx <= l || r <= lx) return;
        if (l <= lx && rx <= r) {
            apply(x, v);
            return;
        }
        push(x);
        int m = (lx + rx) >> 1;
        add(l, r, v, 2 * x + 1, lx, m);
        add(l, r, v, 2 * x + 2, m, rx);
        mn[x] = min(mn[2 * x + 1], mn[2 * x + 2]);
    }

    long long query_min(int l, int r, int x, int lx, int rx) {
        if (rx <= l || r <= lx) return (1LL << 62);
        if (l <= lx && rx <= r) return mn[x];
        push(x);
        int m = (lx + rx) >> 1;
        return min(query_min(l, r, 2 * x + 1, lx, m),
                   query_min(l, r, 2 * x + 2, m, rx));
    }

    void add(int l, int r, long long v) { add(l, r, v, 0, 0, n); }
    long long query_min(int l, int r) { return query_min(l, r, 0, 0, n); }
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
            int l, r;
            cin >> l >> r;
            cout << st.query_min(l, r) << "\n";
        }
    }

    return 0;
}
