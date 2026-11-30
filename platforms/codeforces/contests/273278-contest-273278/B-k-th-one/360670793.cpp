#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int SZ = 1;
    while (SZ < n) SZ <<= 1;

    vector<int> seg(2 * SZ, 0);

    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        seg[SZ + i] = x;
    }
    for (int i = SZ - 1; i >= 1; --i) {
        seg[i] = seg[i << 1] + seg[i << 1 | 1];
    }

    auto flip_point = [&](int idx) {
        int p = SZ + idx;
        seg[p] ^= 1;
        for (p >>= 1; p >= 1; p >>= 1) {
            seg[p] = seg[p << 1] + seg[p << 1 | 1];
        }
    };

    auto kth_one = [&](int k) -> int {
        int v = 1;
        while (v < SZ) {
            int left = v << 1;
            if (seg[left] > k) v = left;
            else {
                k -= seg[left];
                v = left | 1;
            }
        }
        return v - SZ; // guaranteed < n because “enough ones”
    };

    while (m--) {
        int type;
        cin >> type;
        if (type == 1) {
            int i; cin >> i;
            flip_point(i);
        } else {
            int k; cin >> k;
            cout << kth_one(k) << "\n";
        }
    }

    return 0;
}
