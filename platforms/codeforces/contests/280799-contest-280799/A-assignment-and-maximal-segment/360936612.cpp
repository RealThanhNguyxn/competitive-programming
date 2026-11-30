#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum = 0;
    long long pref = 0;
    long long suff = 0;
    long long best = 0;
};

int n, m;
vector<Node> st;
vector<long long> lazyVal;
vector<char> hasLazy;

Node mergeNode(const Node &L, const Node &R) {
    Node res;
    res.sum = L.sum + R.sum;
    res.pref = max(L.pref, L.sum + R.pref);
    res.suff = max(R.suff, R.sum + L.suff);
    res.best = max({L.best, R.best, L.suff + R.pref});
    return res;
}

void applyAssign(int p, int l, int r, long long v) {
    int len = r - l;
    st[p].sum = v * 1LL * len;
    if (v > 0) {
        st[p].pref = st[p].suff = st[p].best = st[p].sum;
    } else {
        st[p].pref = st[p].suff = st[p].best = 0;
    }
    hasLazy[p] = 1;
    lazyVal[p] = v;
}

void push(int p, int l, int r) {
    if (!hasLazy[p] || r - l == 1) return;
    int mid = (l + r) >> 1;
    applyAssign(p << 1, l, mid, lazyVal[p]);
    applyAssign(p << 1 | 1, mid, r, lazyVal[p]);
    hasLazy[p] = 0;
}

void build(int p, int l, int r) {
    if (r - l == 1) {
        st[p] = Node();
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid, r);
    st[p] = mergeNode(st[p << 1], st[p << 1 | 1]);
}

void update(int p, int l, int r, int ql, int qr, long long v) {
    if (qr <= l || r <= ql) return;
    if (ql <= l && r <= qr) {
        applyAssign(p, l, r, v);
        return;
    }
    push(p, l, r);
    int mid = (l + r) >> 1;
    update(p << 1, l, mid, ql, qr, v);
    update(p << 1 | 1, mid, r, ql, qr, v);
    st[p] = mergeNode(st[p << 1], st[p << 1 | 1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    st.assign(4 * n + 5, Node());
    lazyVal.assign(4 * n + 5, 0);
    hasLazy.assign(4 * n + 5, 0);

    build(1, 0, n);

    for (int i = 0; i < m; i++) {
        int l, r;
        long long v;
        cin >> l >> r >> v;
        update(1, 0, n, l, r, v);
        cout << st[1].best << "\n";
    }
    return 0;
}
