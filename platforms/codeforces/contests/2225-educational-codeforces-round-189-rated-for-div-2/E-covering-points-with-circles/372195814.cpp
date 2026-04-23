#include <bits/stdc++.h>
using namespace std;

using ll = long long;

static mt19937 rng((uint32_t)chrono::steady_clock::now().time_since_epoch().count());

ll floor_div(ll a, ll b) {
    // b > 0
    if (a >= 0) return a / b;
    return - ((-a + b - 1) / b);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, r;
    cin >> n >> r;
    vector<pair<ll,ll>> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i].first >> p[i].second;
    }

    ll w = 2LL * r;
    ll h = (ll)ceill(sqrtl(3.0L) * r);

    auto inside = [&](ll x, ll y, ll cx, ll cy) -> bool {
        ll dx = x - cx;
        ll dy = y - cy;
        return dx * dx + dy * dy <= 1LL * r * r;
    };

    vector<pair<ll,ll>> ans;

    while (true) {
        ans.clear();
        int covered = 0;

        // Same spirit as the official solution: try random global shifts.
        ll x0 = (ll)(rng() % 100000);
        ll y0 = (ll)(rng() % 100000);

        for (auto [x, y] : p) {
            bool ok = false;

            ll baseRow = floor_div(y - y0, h);
            for (ll row = baseRow - 2; row <= baseRow + 2 && !ok; ++row) {
                ll shift = ((row & 1LL) ? r : 0LL);
                ll baseCol = floor_div(x - (x0 + shift), w);

                for (ll col = baseCol - 2; col <= baseCol + 2; ++col) {
                    ll cx = x0 + col * w + shift;
                    ll cy = y0 + row * h;
                    if (inside(x, y, cx, cy)) {
                        ans.push_back({cx, cy});
                        ++covered;
                        ok = true;
                        break;
                    }
                }
            }
        }

        if (covered * 100 >= 89 * n) {
            sort(ans.begin(), ans.end());
            ans.erase(unique(ans.begin(), ans.end()), ans.end());

            cout << ans.size() << '\n';
            for (auto [x, y] : ans) {
                cout << x << ' ' << y << '\n';
            }
            break;
        }
    }

    return 0;
}