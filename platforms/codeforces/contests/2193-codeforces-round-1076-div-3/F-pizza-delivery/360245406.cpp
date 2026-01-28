#include <bits/stdc++.h>
using namespace std;

using ll = long long;
static const ll INF = (1LL<<62);

static inline ll cost(ll start, ll lo, ll hi, bool endLo) {
    ll d = hi - lo;
    if (endLo) return min(llabs(start - hi) + d, llabs(start - lo) + 2 * d);
    return min(llabs(start - lo) + d, llabs(start - hi) + 2 * d);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        ll Ax, Ay, Bx, By;
        cin >> n >> Ax >> Ay >> Bx >> By;

        vector<pair<ll,ll>> pts(n);
        for (int i = 0; i < n; i++) cin >> pts[i].first;
        for (int i = 0; i < n; i++) cin >> pts[i].second;

        sort(pts.begin(), pts.end());

        vector<pair<ll,ll>> seg; // (low, high) for each x-group
        seg.reserve(n);
        ll lastX = -1;
        for (auto [x, y] : pts) {
            if (x != lastX) {
                seg.push_back({y, y});
                lastX = x;
            } else {
                seg.back().first = min(seg.back().first, y);
                seg.back().second = max(seg.back().second, y);
            }
        }

        ll lo = seg[0].first, hi = seg[0].second;
        ll dpL = cost(Ay, lo, hi, true);
        ll dpH = cost(Ay, lo, hi, false);
        ll prevLo = lo, prevHi = hi;

        for (int i = 1; i < (int)seg.size(); i++) {
            lo = seg[i].first; hi = seg[i].second;
            ll newL = min(dpL + cost(prevLo, lo, hi, true),
                          dpH + cost(prevHi, lo, hi, true));
            ll newH = min(dpL + cost(prevLo, lo, hi, false),
                          dpH + cost(prevHi, lo, hi, false));
            dpL = newL; dpH = newH;
            prevLo = lo; prevHi = hi;
        }

        ll vertical = min(dpL + llabs(prevLo - By), dpH + llabs(prevHi - By));
        cout << (Bx - Ax) + vertical << '\n';
    }
    return 0;
}
