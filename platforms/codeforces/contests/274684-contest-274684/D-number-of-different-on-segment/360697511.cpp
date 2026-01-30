#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    int SZ = 1;
    while (SZ < n) SZ <<= 1;

    // store bitmask of values 1..40 in each node
    vector<uint64_t> seg(2 * SZ, 0);

    auto mask_of = [&](int v) -> uint64_t {
        return 1ULL << (v - 1); // v in [1..40]
    };

    for (int i = 0; i < n; i++) seg[SZ + i] = mask_of(a[i]);
    for (int i = SZ - 1; i >= 1; --i) seg[i] = seg[i << 1] | seg[i << 1 | 1];

    auto point_set = [&](int idx, int val) {
        int p = SZ + idx;
        seg[p] = mask_of(val);
        for (p >>= 1; p >= 1; p >>= 1) seg[p] = seg[p << 1] | seg[p << 1 | 1];
    };

    auto range_mask = [&](int l, int r) { // [l, r)
        uint64_t res = 0;
        for (l += SZ, r += SZ; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res |= seg[l++];
            if (r & 1) res |= seg[--r];
        }
        return res;
    };

    while (q--) {
        int type, x, y;
        cin >> type >> x >> y;
        if (type == 1) {
            int l = x - 1, r = y;
            uint64_t msk = range_mask(l, r);
            cout << __builtin_popcountll(msk) << "\n";
        } else {
            int idx = x - 1;
            point_set(idx, y);
        }
    }

    return 0;
}
