#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;

        vector<array<int,2>> a(n); // {y, x}
        for (int i = 0; i < n; i++) {
            int x, y;
            cin >> x >> y;
            a[i] = {y, x};
        }
        sort(a.begin(), a.end(), [&](const auto& p, const auto& q){
            if (p[0] != q[0]) return p[0] > q[0];
            return p[1] > q[1];
        });

        multiset<int> s;     // keep largest (k+1) energies
        ll cur = 0, mx = 0;  // mx: best without shop
        int ptr = 0;

        vector<ll> pref(n + 1, 0); // pref[k] = best sum of k own particles with y>=k (then prefix max)

        for (int k = n; k >= 0; k--) {
            while (ptr < n && a[ptr][0] >= k) {
                cur += a[ptr][1];
                s.insert(a[ptr][1]);
                ptr++;
            }
            while ((int)s.size() > k + 1) {
                auto it = s.begin(); // smallest among kept
                cur -= *it;
                s.erase(it);
            }

            mx = max(mx, cur); // choose up to (k+1) among y>=k

            // best taking k own particles among y>=k
            // s currently holds top min(cnt, k+1); if it has k+1, drop smallest to get top k
            if ((int)s.size() <= k) pref[k] = cur;
            else pref[k] = cur - *s.begin();
        }

        for (int k = 1; k <= n; k++) pref[k] = max(pref[k], pref[k - 1]);

        vector<ll> ans(m);
        for (int i = 0; i < m; i++) {
            int x, y;
            cin >> x >> y;
            if (y > n) y = n;
            ans[i] = max(mx, pref[y] + (ll)x);
        }

        for (int i = 0; i < m; i++) {
            cout << ans[i] << (i + 1 == m ? '\n' : ' ');
        }
    }
    return 0;
}