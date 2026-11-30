#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int x, y;
        cin >> x >> y;
        int n = x + y;

        // Impossible cases
        if ((x == 0 && n % 2 == 0) || x > n / 2) {
            cout << "NO\n";
            continue;
        }

        cout << "YES\n";

        int m = 2 * x + (n % 2);

        // Build path 1-2-...-m
        for (int i = 2; i <= m; i++) {
            cout << i - 1 << ' ' << i << '\n';
        }

        // Attach all remaining nodes to m
        for (int i = m + 1; i <= n; i++) {
            cout << m << ' ' << i << '\n';
        }
    }

    return 0;
}