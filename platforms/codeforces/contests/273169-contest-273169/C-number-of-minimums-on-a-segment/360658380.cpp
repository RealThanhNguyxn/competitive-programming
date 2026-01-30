#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long mn;
    int cnt;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    const long long INF = (1LL << 62);
    vector<Node> seg(2LL * n, {INF, 0});

    auto merge_node = [&](const Node& a, const Node& b) -> Node {
        if (a.mn < b.mn) return a;
        if (b.mn < a.mn) return b;
        return {a.mn, a.cnt + b.cnt};
    };

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        seg[n + i] = {x, 1};
    }
    for (int i = n - 1; i > 0; --i) seg[i] = merge_node(seg[i << 1], seg[i << 1 | 1]);

    auto set_point = [&](int idx, long long val) {
        int p = idx + n;
        seg[p] = {val, 1};
        for (p >>= 1; p > 0; p >>= 1) seg[p] = merge_node(seg[p << 1], seg[p << 1 | 1]);
    };

    auto range_query = [&](int l, int r) {
        Node left = {INF, 0}, right = {INF, 0};
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) left = merge_node(left, seg[l++]);
            if (r & 1) right = merge_node(seg[--r], right);
        }
        return merge_node(left, right);
    };

    while (m--) {
        int type;
        cin >> type;
        if (type == 1) {
            int i;
            long long v;
            cin >> i >> v;
            set_point(i, v);
        } else {
            int l, r;
            cin >> l >> r;
            Node ans = range_query(l, r);
            cout << ans.mn << " " << ans.cnt << "\n";
        }
    }
    return 0;
}
