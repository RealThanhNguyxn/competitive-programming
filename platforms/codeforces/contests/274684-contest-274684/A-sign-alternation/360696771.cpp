#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int SZ = 1;
    while (SZ < n) SZ <<= 1;

    vector<long long> seg(2 * SZ, 0);

    auto point_set = [&](int idx, long long val) { // idx: 0-based
        int p = SZ + idx;
        seg[p] = val;
        for (p >>= 1; p >= 1; p >>= 1) seg[p] = seg[p << 1] + seg[p << 1 | 1];
    };

    auto range_sum = [&](int l, int r) { // [l, r)
        long long res = 0;
        for (l += SZ, r += SZ; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res += seg[l++];
            if (r & 1) res += seg[--r];
        }
        return res;
    };

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        if (i % 2 == 1) x = -x;     // store signed value
        point_set(i, x);
    }

    int m;
    cin >> m;
    while (m--) {
        int type, i;
        long long j;
        cin >> type >> i >> j;
        if (type == 0) {
            int idx = i - 1;
            long long val = j;
            if (idx % 2 == 1) val = -val;
            point_set(idx, val);
        } else {
            int l = i - 1;
            int r = (int)j - 1;
            long long ans = range_sum(l, r + 1);
            if (l % 2 == 1) ans = -ans; // fix to start with +
            cout << ans << "\n";
        }
    }

    return 0;
}
