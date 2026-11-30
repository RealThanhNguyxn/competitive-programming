#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> seg(2LL * n);
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        seg[n + i] = x;
    }
    for (int i = n - 1; i > 0; --i) seg[i] = seg[i << 1] + seg[i << 1 | 1];

    auto set_point = [&](int idx, long long val) {
        int p = idx + n;
        seg[p] = val;
        for (p >>= 1; p > 0; p >>= 1) seg[p] = seg[p << 1] + seg[p << 1 | 1];
    };

    auto range_sum = [&](int l, int r) {
        long long res = 0;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res += seg[l++];
            if (r & 1) res += seg[--r];
        }
        return res;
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
            cout << range_sum(l, r) << "\n";
        }
    }
    return 0;
}
