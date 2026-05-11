#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll INF = (ll)1e15;

struct SegTree {
    int n;
    vector<ll> mn, lazy;

    SegTree(int n_) : n(n_), mn(4 * n_, 0), lazy(4 * n_, 0) {}

    void apply(int v, ll x) {
        mn[v] += x;
        lazy[v] += x;
    }

    void push(int v) {
        if (lazy[v] == 0) return;
        apply(v * 2, lazy[v]);
        apply(v * 2 + 1, lazy[v]);
        lazy[v] = 0;
    }

    void range_add(int v, int l, int r, int ql, int qr, ll x) {
        if (ql > qr || r < ql || qr < l) return;

        if (ql <= l && r <= qr) {
            apply(v, x);
            return;
        }

        push(v);
        int mid = (l + r) / 2;
        range_add(v * 2, l, mid, ql, qr, x);
        range_add(v * 2 + 1, mid + 1, r, ql, qr, x);
        mn[v] = min(mn[v * 2], mn[v * 2 + 1]);
    }

    void range_add(int l, int r, ll x) {
        l = max(l, 0);
        r = min(r, n - 1);
        if (l > r) return;
        range_add(1, 0, n - 1, l, r, x);
    }

    void point_set(int v, int l, int r, int pos, ll val) {
        if (l == r) {
            mn[v] = val;
            lazy[v] = 0;
            return;
        }

        push(v);
        int mid = (l + r) / 2;
        if (pos <= mid) point_set(v * 2, l, mid, pos, val);
        else point_set(v * 2 + 1, mid + 1, r, pos, val);

        mn[v] = min(mn[v * 2], mn[v * 2 + 1]);
    }

    void point_set(int pos, ll val) {
        point_set(1, 0, n - 1, pos, val);
    }

    ll query_min(int v, int l, int r, int ql, int qr) {
        if (ql > qr || r < ql || qr < l) return INF;

        if (ql <= l && r <= qr) return mn[v];

        push(v);
        int mid = (l + r) / 2;
        return min(
            query_min(v * 2, l, mid, ql, qr),
            query_min(v * 2 + 1, mid + 1, r, ql, qr)
        );
    }

    ll query_min(int l, int r) {
        l = max(l, 0);
        r = min(r, n - 1);
        if (l > r) return INF;
        return query_min(1, 0, n - 1, l, r);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        int SZ = n + 3;
        SegTree seg(SZ);

        unordered_map<int, int> freq;
        freq.reserve(n * 2 + 5);

        int ans = 0;

        // Initially, to get mex >= 1, we need to create value 0.
        // So receiver 0 exists.
        seg.point_set(0, -1);

        for (int pos = 0; pos < n; pos++) {
            int x;
            cin >> x;

            if (freq[x] > 0 || x > ans) {
                // x is an offerer.
                // It can create y if x >= 2y + 1.
                seg.range_add(0, (x - 1) / 2, +1);
            } else {
                // First occurrence of x, and x is currently needed.
                // Use it to fix value x exactly.
                seg.point_set(x, INF);
                seg.range_add(0, x, +1);
            }

            freq[x]++;

            while (seg.query_min(0, ans) >= 0) {
                ans++;

                // Now try to also create value ans.
                seg.range_add(0, ans, -1);

                if (freq[ans] > 0) {
                    // One existing ans should now be used as a fixed exact value,
                    // not as an offerer.
                    seg.point_set(ans, INF);
                    seg.range_add(0, (ans - 1) / 2, -1);
                    seg.range_add(0, ans, +1);
                }
            }

            cout << ans << " \n"[pos == n - 1];
        }
    }

    return 0;
}