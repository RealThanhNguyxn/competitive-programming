#include <bits/stdc++.h>
using namespace std;

using ll = long long;

static vector<pair<int,int>> solve_case(int n, ll m) {
    if (m == 1 || m == 2 || m == 4 || m == 6) return {};

    if (m == 12) {
        vector<pair<int,int>> e;
        for (int x = 1; x <= 6; x++) {
            for (int y = x + 1; y <= 6; y++) {
                if (max(x, y) >= 4) e.push_back({x, y});
            }
        }
        return e;
    }

    if (n == 6 && m == 11) {
        return {
            {1,2},{1,3},
            {2,4},{2,5},{2,6},
            {3,4},{3,5},{3,6},
            {4,5},{4,6},{5,6}
        };
    }

    if (n == 8 && m == 22) {
        vector<pair<int,int>> e;
        for (int v = 1; v <= 7; v++)
            for (int u = v + 1; u <= 7; u++)
                e.push_back({v, u});
        e.push_back({7, 8});
        return e;
    }

    if (n == 10 && m == 39) {
        vector<pair<int,int>> e;
        for (int x = 1; x <= n - 1; x++)
            for (int y = x + 1; y <= n - 1; y++)
                e.push_back({x, y});
        for (int x = 1; x <= 3; x++) e.push_back({n, x});
        return e;
    }

    vector<pair<int,int>> edges;

    if (n % 2 == 1) {
        while (m <= 1LL * (n - 2) * (n - 3) / 2) n -= 2;

        ll q = (2 * m) / n;
        ll r = (2 * m) % n;

        if (q % 2 == 0) {
            for (int v = 0; v < n; v++) {
                for (int p = 0; p < q / 2; p++) {
                    int u = (v + 1 + p) % n;
                    edges.push_back({v + 1, u + 1});
                }
            }
            for (int v = 0; v < r / 2; v++) {
                edges.push_back({v + 1, (v + n / 2) % n + 1});
            }
        } else {
            int d = (int)((n - r) / 2);
            for (int v = 0; v < n; v++) {
                for (int p = 0; p < (q + 1) / 2; p++) {
                    if (v % 2 == 0 && p == 0 && d) { d--; continue; }
                    int u = (v + 1 + p) % n;
                    edges.push_back({v + 1, u + 1});
                }
            }
        }
        return edges;
    }

    ll full = 1LL * n * (n - 1) / 2;
    ll rest = full - m;

    if (rest == 0 || rest == 1 || rest == 2 || rest == 4 || rest == 6) return {};

    if (m <= 1LL * (n - 1) * (n - 2) / 2) {
        return solve_case(n - 1, m);
    }

    vector<pair<int,int>> inv = solve_case(n - 1, rest);
    for (auto &p : inv) if (p.first > p.second) swap(p.first, p.second);
    sort(inv.begin(), inv.end());

    vector<pair<int,int>> e;
    int i = 0;
    for (int v = 1; v <= n; v++) {
        for (int u = v + 1; u <= n; u++) {
            if (i < (int)inv.size() && inv[i] == make_pair(v, u)) { i++; continue; }
            e.push_back({v, u});
        }
    }
    return e;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        ll m;
        cin >> n >> m;

        auto ans = solve_case(n, m);
        if (ans.empty()) {
            cout << "No\n";
        } else {
            cout << "Yes\n";
            for (auto &ed : ans) cout << ed.first << " " << ed.second << "\n";
        }
    }
    return 0;
}