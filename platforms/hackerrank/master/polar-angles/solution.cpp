#include <bits/stdc++.h>
using namespace std;

int half(int x, int y) {
    // 0 for angles in [0, pi), 1 for [pi, 2pi).
    if (y > 0 || (y == 0 && x > 0)) return 0;
    return 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<pair<int, int>> pts(n);
    for (auto& p : pts) cin >> p.first >> p.second;
    sort(pts.begin(), pts.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        int ha = half(a.first, a.second), hb = half(b.first, b.second);
        if (ha != hb) return ha < hb;
        long long cr = 1LL * a.first * b.second - 1LL * a.second * b.first;
        if (cr != 0) return cr > 0;
        long long da = 1LL * a.first * a.first + 1LL * a.second * a.second;
        long long db = 1LL * b.first * b.first + 1LL * b.second * b.second;
        return da < db;
    });
    for (auto& p : pts) cout << p.first << ' ' << p.second << "\n";
    return 0;
}
