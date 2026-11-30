#include <bits/stdc++.h>
using namespace std;

struct Point {
    long long x, y;
    int id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        vector<Point> p(n);
        for (int i = 0; i < n; ++i) {
            cin >> p[i].x >> p[i].y;
            p[i].id = i + 1;
        }

        sort(p.begin(), p.end(), [](const Point& a, const Point& b) {
            return a.y < b.y;
        });

        vector<int> L, R;
        vector<array<int, 3>> ans;
        ans.reserve(2 * n);

        L.push_back(0);
        R.push_back(0);

        for (int i = 1; i < n; ++i) {
            while (!L.empty() && p[i].x < p[L.back()].x) {
                int j = L.back();
                L.pop_back();
                if (!L.empty()) {
                    int k = L.back();
                    ans.push_back({p[i].id, p[j].id, p[k].id});
                }
            }
            L.push_back(i);

            while (!R.empty() && p[i].x > p[R.back()].x) {
                int j = R.back();
                R.pop_back();
                if (!R.empty()) {
                    int k = R.back();
                    ans.push_back({p[i].id, p[j].id, p[k].id});
                }
            }
            R.push_back(i);
        }

        cout << ans.size() << '\n';
        for (auto &tri : ans) {
            cout << tri[0] << ' ' << tri[1] << ' ' << tri[2] << '\n';
        }
    }

    return 0;
}