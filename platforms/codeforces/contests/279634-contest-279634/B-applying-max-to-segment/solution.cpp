#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int SZ = 1;
    while (SZ < n) SZ <<= 1;

    // seg[v] stores a pending "chmax" value for the whole node segment
    vector<long long> seg(2 * SZ, 0);

    auto range_chmax = [&](int l, int r, long long v) {
        for (l += SZ, r += SZ; l < r; l >>= 1, r >>= 1) {
            if (l & 1) seg[l] = max(seg[l], v), l++;
            if (r & 1) --r, seg[r] = max(seg[r], v);
        }
    };

    auto point_get = [&](int i) -> long long {
        long long res = 0;
        for (int v = SZ + i; v >= 1; v >>= 1) res = max(res, seg[v]);
        return res;
    };

    while (m--) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r;
            long long v;
            cin >> l >> r >> v;
            range_chmax(l, r, v);
        } else {
            int i;
            cin >> i;
            cout << point_get(i) << "\n";
        }
    }

    return 0;
}
