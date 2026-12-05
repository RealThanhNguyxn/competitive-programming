#include <bits/stdc++.h>
using namespace std;

using ll = long long;
static const ll INF = (1LL << 62);

ll solve_rec(const vector<ll>& a) {
    if (a.empty()) return 0;
    // a is sorted non-decreasing, so a.back()==1 => all are 1
    if (a.back() == 1) return 5; // 1 + 5 = 6 is the smallest special

    int mod6 = (int)(a[0] % 6);
    array<vector<ll>, 7> groups;
    for (ll x : a) {
        if ((int)(x % 6) != mod6) return INF; // impossible to make all divisible by 6 with same shift
        ll b = (x - mod6) / 6;               // integer
        groups[(int)(b % 7)].push_back(x);   // keep order => still sorted in each group
    }

    ll ans = INF;
    for (int r = 0; r < 7; r++) {
        // choose k in [0,41] so that:
        //  - mod6 + k is divisible by 6
        //  - elements with ( (x-mod6)/6 % 7 == r ) become divisible by 7 after shifting => divisible by 42
        ll k = (42 - 6LL * r - mod6) % 42;

        vector<ll> nxt;
        nxt.reserve(groups[r].size());
        for (ll x : groups[r]) {
            // For this r, (x + k) is divisible by 42 by construction
            nxt.push_back((x + k) / 42);
        }

        ll rec = solve_rec(nxt);
        if (rec >= INF) continue;

        __int128 cand = (__int128)k + (__int128)42 * rec;
        if (cand < ans) ans = (ll)cand;
    }
    return ans;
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
        for (auto &x : a) cin >> x;
        sort(a.begin(), a.end());

        ll res = solve_rec(a);
        if (res >= INF) cout << -1 << '\n';
        else cout << res << '\n';
    }
    return 0;
}