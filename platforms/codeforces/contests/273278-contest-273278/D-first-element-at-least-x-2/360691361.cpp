#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int SZ = 1;
    while (SZ < n) SZ <<= 1;

    const long long NEG = -1;
    vector<long long> seg(2 * SZ, NEG);

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        seg[SZ + i] = x;
    }
    for (int i = SZ - 1; i >= 1; --i) seg[i] = max(seg[i << 1], seg[i << 1 | 1]);

    auto set_point = [&](int idx, long long val) {
        int p = SZ + idx;
        seg[p] = val;
        for (p >>= 1; p >= 1; p >>= 1) seg[p] = max(seg[p << 1], seg[p << 1 | 1]);
    };

    function<int(int,int,int,int,long long)> find_first = [&](int v, int tl, int tr, int l, long long x) -> int {
        if (tr <= l || seg[v] < x) return -1;
        if (tr - tl == 1) return tl;
        int tm = (tl + tr) >> 1;
        int res = find_first(v << 1, tl, tm, l, x);
        if (res != -1) return res;
        return find_first(v << 1 | 1, tm, tr, l, x);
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
            long long x;
            int l;
            cin >> x >> l;
            int ans = find_first(1, 0, SZ, l, x);
            if (ans >= n) ans = -1;
            cout << ans << "\n";
        }
    }

    return 0;
}
