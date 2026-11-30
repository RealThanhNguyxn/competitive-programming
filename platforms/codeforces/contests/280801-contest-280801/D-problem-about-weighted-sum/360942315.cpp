#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<long long> sumA, sumIA, lazy;

    SegTree(int n_) : n(n_), sumA(4*n_, 0), sumIA(4*n_, 0), lazy(4*n_, 0) {}

    static long long sumIndex(int l, int r) { // l..r inclusive
        long long len = r - l + 1LL;
        return (long long)(l + r) * len / 2;
    }

    void build(int v, int tl, int tr, const vector<long long>& a) {
        if (tl == tr) {
            sumA[v] = a[tl];
            sumIA[v] = a[tl] * 1LL * tl;
            return;
        }
        int tm = (tl + tr) >> 1;
        build(v<<1, tl, tm, a);
        build(v<<1|1, tm+1, tr, a);
        pull(v);
    }

    void pull(int v) {
        sumA[v] = sumA[v<<1] + sumA[v<<1|1];
        sumIA[v] = sumIA[v<<1] + sumIA[v<<1|1];
    }

    void apply_add(int v, int tl, int tr, long long d) {
        long long len = tr - tl + 1LL;
        sumA[v] += d * len;
        sumIA[v] += d * sumIndex(tl, tr);
        lazy[v] += d;
    }

    void push(int v, int tl, int tr) {
        if (lazy[v] == 0 || tl == tr) return;
        int tm = (tl + tr) >> 1;
        apply_add(v<<1, tl, tm, lazy[v]);
        apply_add(v<<1|1, tm+1, tr, lazy[v]);
        lazy[v] = 0;
    }

    void range_add(int v, int tl, int tr, int l, int r, long long d) {
        if (l > tr || r < tl) return;
        if (l <= tl && tr <= r) {
            apply_add(v, tl, tr, d);
            return;
        }
        push(v, tl, tr);
        int tm = (tl + tr) >> 1;
        range_add(v<<1, tl, tm, l, r, d);
        range_add(v<<1|1, tm+1, tr, l, r, d);
        pull(v);
    }

    pair<long long,long long> range_query(int v, int tl, int tr, int l, int r) {
        if (l > tr || r < tl) return {0LL, 0LL};
        if (l <= tl && tr <= r) return {sumA[v], sumIA[v]};
        push(v, tl, tr);
        int tm = (tl + tr) >> 1;
        auto L = range_query(v<<1, tl, tm, l, r);
        auto R = range_query(v<<1|1, tm+1, tr, l, r);
        return {L.first + R.first, L.second + R.second};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    SegTree st(n);
    st.build(1, 1, n, a);

    while (m--) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r;
            long long d;
            cin >> l >> r >> d;
            st.range_add(1, 1, n, l, r, d);
        } else {
            int l, r;
            cin >> l >> r;
            auto res = st.range_query(1, 1, n, l, r);
            long long S = res.first;
            long long SI = res.second;
            long long ans = SI - 1LL * (l - 1) * S;
            cout << ans << "\n";
        }
    }
    return 0;
}
