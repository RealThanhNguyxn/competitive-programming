#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> p(n);
    for (int i = 0; i < n; i++) cin >> p[i];

    int SZ = 1;
    while (SZ < n) SZ <<= 1;

    vector<int> seg(2 * SZ, 0);

    auto add = [&](int idx, int val) {
        int v = SZ + idx;
        seg[v] += val;
        for (v >>= 1; v >= 1; v >>= 1) seg[v] = seg[v << 1] + seg[v << 1 | 1];
    };

    auto sum = [&](int l, int r) { // [l, r)
        int res = 0;
        for (l += SZ, r += SZ; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res += seg[l++];
            if (r & 1) res += seg[--r];
        }
        return res;
    };

    for (int i = 0; i < n; i++) {
        int x = p[i] - 1;                 // 0..n-1
        int greater_before = sum(x + 1, n);
        cout << greater_before << (i + 1 == n ? '\n' : ' ');
        add(x, 1);
    }

    return 0;
}
