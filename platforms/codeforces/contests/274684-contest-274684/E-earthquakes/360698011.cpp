#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int SZ = 1;
    while (SZ < n) SZ <<= 1;

    const long long INF = (1LL << 62);
    vector<long long> mn(2 * SZ, INF); // mn[v] = minimum strength in node segment (empty = INF)

    auto point_set = [&](int idx, long long val) {
        int v = SZ + idx;
        mn[v] = val;
        v >>= 1;
        while (v) {
            mn[v] = min(mn[v << 1], mn[v << 1 | 1]);
            v >>= 1;
        }
    };

    function<long long(int,int,int,int,int,long long)> destroy =
        [&](int v, int tl, int tr, int l, int r, long long p) -> long long {
            if (r <= tl || tr <= l) return 0;
            if (mn[v] > p) return 0;
            if (tr - tl == 1) { // leaf
                mn[v] = INF;
                return 1;
            }
            int tm = (tl + tr) >> 1;
            long long res = 0;
            res += destroy(v << 1, tl, tm, l, r, p);
            res += destroy(v << 1 | 1, tm, tr, l, r, p);
            mn[v] = min(mn[v << 1], mn[v << 1 | 1]);
            return res;
        };

    while (m--) {
        int type;
        cin >> type;
        if (type == 1) {
            int i;
            long long h;
            cin >> i >> h;
            point_set(i, h);
        } else {
            int l, r;
            long long p;
            cin >> l >> r >> p;
            cout << destroy(1, 0, SZ, l, r, p) << "\n";
        }
    }

    return 0;
}
