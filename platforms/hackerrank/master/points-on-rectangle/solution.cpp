#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    if (!(cin >> q)) return 0;
    while (q--) {
        int n;
        cin >> n;
        vector<pair<int, int>> pts(n);
        int xmin = INT_MAX, xmax = INT_MIN, ymin = INT_MAX, ymax = INT_MIN;
        for (auto& p : pts) {
            cin >> p.first >> p.second;
            xmin = min(xmin, p.first);
            xmax = max(xmax, p.first);
            ymin = min(ymin, p.second);
            ymax = max(ymax, p.second);
        }
        bool ok = true;
        if (xmin != xmax && ymin != ymax) {
            for (auto& p : pts) {
                bool onEdge = p.first == xmin || p.first == xmax ||
                              p.second == ymin || p.second == ymax;
                if (!onEdge) ok = false;
            }
        }
        cout << (ok ? "YES" : "NO") << "\n";
    }
    return 0;
}
