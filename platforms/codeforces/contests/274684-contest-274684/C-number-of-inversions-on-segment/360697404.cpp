#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long inv = 0;
    array<int, 41> cnt{};
    Node() { cnt.fill(0); }
};

static Node merge_node(const Node& L, const Node& R) {
    Node res;
    res.inv = L.inv + R.inv;

    long long cross = 0;
    long long prefRight = 0; // count of right values < current val
    for (int val = 1; val <= 40; val++) {
        cross += 1LL * L.cnt[val] * prefRight;
        prefRight += R.cnt[val];
    }
    res.inv += cross;

    for (int val = 1; val <= 40; val++) res.cnt[val] = L.cnt[val] + R.cnt[val];
    return res;
}

static Node make_leaf(int v) {
    Node x;
    x.cnt[v] = 1;
    x.inv = 0;
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    int SZ = 1;
    while (SZ < n) SZ <<= 1;

    vector<Node> seg(2 * SZ);
    for (int i = 0; i < n; i++) seg[SZ + i] = make_leaf(a[i]);
    for (int i = SZ - 1; i >= 1; --i) seg[i] = merge_node(seg[i << 1], seg[i << 1 | 1]);

    auto point_set = [&](int idx, int val) {
        int p = SZ + idx;
        seg[p] = make_leaf(val);
        for (p >>= 1; p >= 1; p >>= 1) seg[p] = merge_node(seg[p << 1], seg[p << 1 | 1]);
    };

    auto range_query = [&](int l, int r) { // [l, r)
        Node leftAcc, rightAcc; // identity = empty
        for (l += SZ, r += SZ; l < r; l >>= 1, r >>= 1) {
            if (l & 1) leftAcc = merge_node(leftAcc, seg[l++]);
            if (r & 1) rightAcc = merge_node(seg[--r], rightAcc);
        }
        return merge_node(leftAcc, rightAcc);
    };

    while (q--) {
        int type, x, y;
        cin >> type >> x >> y;
        if (type == 1) {
            int l = x - 1;
            int r = y; // exclusive
            Node ans = range_query(l, r);
            cout << ans.inv << "\n";
        } else {
            int idx = x - 1;
            point_set(idx, y);
        }
    }

    return 0;
}
