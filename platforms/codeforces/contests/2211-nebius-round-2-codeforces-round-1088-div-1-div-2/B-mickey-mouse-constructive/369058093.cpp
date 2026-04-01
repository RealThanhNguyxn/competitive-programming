#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long x, y;
        cin >> x >> y;

        long long s = llabs(x - y);

        long long ans = 1;
        if (s == 0) {
            ans = 1;
        } else {
            ans = 0;
            for (long long d = 1; d * d <= s; d++) {
                if (s % d == 0) {
                    ans++;
                    if (d * d != s) ans++;
                }
            }
        }

        cout << ans << '\n';

        bool first = true;
        for (int i = 0; i < x; i++) {
            if (!first) cout << ' ';
            cout << 1;
            first = false;
        }
        for (int i = 0; i < y; i++) {
            if (!first) cout << ' ';
            cout << -1;
            first = false;
        }
        cout << '\n';
    }

    return 0;
}