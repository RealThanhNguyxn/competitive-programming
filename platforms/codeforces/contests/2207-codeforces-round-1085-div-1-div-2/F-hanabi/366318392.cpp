#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = (ll)4e18;

struct SegTree {
    int n;
    vector<ll> st;
    SegTree(int n = 0) { init(n); }

    void init(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        st.assign(2 * n, INF);
    }

    void update(int pos, ll val) {
        pos += n;
        st[pos] = val;
        for (pos >>= 1; pos; pos >>= 1) {
            st[pos] = min(st[pos << 1], st[pos << 1 | 1]);
        }
    }

    ll query(int l, int r) { // [l, r)
        if (l >= r) return INF;
        ll res = INF;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = min(res, st[l++]);
            if (r & 1) res = min(res, st[--r]);
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        int nm = n * m;

        vector<int> r(nm), c(nm);
        for (int i = 0; i < nm; ++i) cin >> r[i];
        for (int i = 0; i < nm; ++i) cin >> c[i];

        vector<vector<int>> order(m + 1);
        for (int i = 0; i < nm; ++i) {
            order[c[i]].push_back(r[i]);
        }

        // fixes[col] = forced ranks for this color, with sentinels 0 and n+1
        vector<vector<int>> fixes(m + 1);
        vector<int> globalForced(n + 1, 0);

        for (int col = 1; col <= m; ++col) {
            vector<int> fx;
            fx.push_back(0);

            int cur = 1;
            for (int x : order[col]) {
                while (x > cur) {
                    fx.push_back(cur);
                    globalForced[cur] = 1;
                    ++cur;
                }
                if (x == cur) ++cur;
            }

            fx.push_back(n + 1);
            fixes[col] = move(fx);
        }

        vector<ll> dpR(n + 1, INF), dpC(n + 1, INF);
        dpR[0] = dpC[0] = 0;

        SegTree seg(n + 1);
        seg.update(0, 0); // dpC[0] - 0

        vector<int> ptr(m + 1, 0); // pointer to latest fix <= current i

        for (int i = 1; i <= n; ++i) {
            dpR[i] = min(dpR[i - 1], dpC[i - 1]) + 1;

            if (!globalForced[i]) {
                vector<int> bounds;
                bounds.reserve(m + 1);
                bounds.push_back(-1);

                for (int col = 1; col <= m; ++col) {
                    while (ptr[col] + 1 < (int)fixes[col].size() &&
                           fixes[col][ptr[col] + 1] <= i) {
                        ++ptr[col];
                    }
                    bounds.push_back(fixes[col][ptr[col]]);
                }

                sort(bounds.begin(), bounds.end());

                ll best = INF;
                for (int j = 0; j <= m; ++j) {
                    int L = bounds[j] + 1;
                    ll q = seg.query(L, i); // k in [L, i-1]
                    if (q == INF) continue;
                    best = min(best, q + (i - 1) + (m - j));
                }

                dpC[i] = best;
                seg.update(i, dpC[i] - i);
            }
        }

        cout << min(dpR[n], dpC[n]) - 1 << '\n';
    }

    return 0;
}