#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum;
    long long pref;
    long long suf;
    long long best;
};

static Node make_leaf(long long v) {
    long long x = max(0LL, v);   // allow empty segment
    return {v, x, x, x};
}

static Node merge_node(const Node& a, const Node& b) {
    Node r;
    r.sum  = a.sum + b.sum;
    r.pref = max(a.pref, a.sum + b.pref);
    r.suf  = max(b.suf, b.sum + a.suf);
    r.best = max({a.best, b.best, a.suf + b.pref});
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int SZ = 1;
    while (SZ < n) SZ <<= 1;

    vector<Node> seg(2 * SZ, make_leaf(0)); // neutral extra leaves = 0

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        seg[SZ + i] = make_leaf(x);
    }
    for (int i = SZ - 1; i >= 1; --i) seg[i] = merge_node(seg[i << 1], seg[i << 1 | 1]);

    auto set_point = [&](int idx, long long val) {
        int p = SZ + idx;
        seg[p] = make_leaf(val);
        for (p >>= 1; p >= 1; p >>= 1) seg[p] = merge_node(seg[p << 1], seg[p << 1 | 1]);
    };

    cout << seg[1].best << "\n";
    while (m--) {
        int i;
        long long v;
        cin >> i >> v;
        set_point(i, v);
        cout << seg[1].best << "\n";
    }
    return 0;
}
