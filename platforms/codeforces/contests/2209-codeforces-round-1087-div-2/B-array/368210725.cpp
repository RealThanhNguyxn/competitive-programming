#include <bits/stdc++.h>
using namespace std;

using ll = long long;

static inline ll floor_half(ll x) {
    ll q = x / 2;
    ll r = x % 2;
    if (r < 0) --q;   // fix truncation toward 0 for negative odd x
    return q;
}

static inline ll ceil_half(ll x) {
    ll q = x / 2;
    ll r = x % 2;
    if (r > 0) ++q;   // fix truncation toward 0 for positive odd x
    return q;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<ll> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        vector<int> ans(n);

        for (int i = 0; i < n; ++i) {
            vector<pair<ll, int>> events;
            events.reserve(n - i - 1);

            int cur = 0;

            for (int j = i + 1; j < n; ++j) {
                if (a[j] < a[i]) {
                    ++cur; // true for very small k
                    ll s = a[i] + a[j];
                    ll p = ceil_half(s);     // becomes false starting at k = p
                    events.push_back({p, -1});
                } else if (a[j] > a[i]) {
                    ll s = a[i] + a[j];
                    ll p = floor_half(s) + 1; // becomes true starting at k = p
                    events.push_back({p, +1});
                }
            }

            sort(events.begin(), events.end());

            int best = cur;
            for (int p = 0; p < (int)events.size();) {
                ll pos = events[p].first;
                int delta = 0;
                while (p < (int)events.size() && events[p].first == pos) {
                    delta += events[p].second;
                    ++p;
                }
                cur += delta;
                if (cur > best) best = cur;
            }

            ans[i] = best;
        }

        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }

    return 0;
}