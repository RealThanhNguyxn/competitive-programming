#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> ones;
    vector<char> lazy;

    SegTree(int n_) : n(n_), ones(4 * n_, 0), lazy(4 * n_, 0) {}

    void apply_flip(int v, int tl, int tr) {
        ones[v] = (tr - tl) - ones[v];
        lazy[v] ^= 1;
    }

    void push(int v, int tl, int tr) {
        if (!lazy[v] || tr - tl == 1) return;
        int tm = (tl + tr) >> 1;
        apply_flip(v << 1, tl, tm);
        apply_flip(v << 1 | 1, tm, tr);
        lazy[v] = 0;
    }

    void flip(int v, int tl, int tr, int l, int r) {
        if (l >= tr || r <= tl) return;
        if (l <= tl && tr <= r) {
            apply_flip(v, tl, tr);
            return;
        }
        push(v, tl, tr);
        int tm = (tl + tr) >> 1;
        flip(v << 1, tl, tm, l, r);
        flip(v << 1 | 1, tm, tr, l, r);
        ones[v] = ones[v << 1] + ones[v << 1 | 1];
    }

    int kth_one(int v, int tl, int tr, int k) {
        if (tr - tl == 1) return tl;
        push(v, tl, tr);
        int tm = (tl + tr) >> 1;
        int leftOnes = ones[v << 1];
        if (k < leftOnes) return kth_one(v << 1, tl, tm, k);
        return kth_one(v << 1 | 1, tm, tr, k - leftOnes);
    }

    void flip(int l, int r) { flip(1, 0, n, l, r); }
    int kth_one(int k) { return kth_one(1, 0, n, k); }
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
            cin >> l >> r;
            st.flip(l, r);
        } else {
            int k;
            cin >> k;
            cout << st.kth_one(k) << "\n";
        }
    }
    return 0;
}
