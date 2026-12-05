#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, x, y;
        cin >> n >> x >> y;

        vector<int> outside, inside;
        outside.reserve(n);
        inside.reserve(n);

        for (int i = 0; i < n; i++) {
            int v;
            cin >> v;
            if (i >= x && i < y) inside.push_back(v);   // between portals
            else outside.push_back(v);                  // outside portals
        }

        if (!inside.empty()) {
            auto it = min_element(inside.begin(), inside.end());
            rotate(inside.begin(), it, inside.end());
        }

        int firstInside = inside.empty() ? INT_MAX : inside[0];

        int pos = 0;
        while (pos < (int)outside.size() && outside[pos] < firstInside) pos++;

        bool first = true;
        for (int i = 0; i < pos; i++) {
            if (!first) cout << ' ';
            first = false;
            cout << outside[i];
        }
        for (int v : inside) {
            if (!first) cout << ' ';
            first = false;
            cout << v;
        }
        for (int i = pos; i < (int)outside.size(); i++) {
            if (!first) cout << ' ';
            first = false;
            cout << outside[i];
        }
        cout << '\n';
    }
    return 0;
}