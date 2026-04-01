#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        vector<int64> a(n), b(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        for (int i = 0; i < n; ++i) cin >> b[i]; // In C1, b[i] = a[i], but we still read it.

        vector<int64> g(n - 1);
        for (int i = 0; i + 1 < n; ++i) {
            g[i] = std::gcd(a[i], a[i + 1]);
        }

        int ans = 0;

        // First element
        if (g[0] < a[0]) ans++;

        // Internal elements
        for (int i = 1; i + 1 < n; ++i) {
            int64 x = g[i - 1] / std::gcd(g[i - 1], g[i]) * g[i]; // lcm
            if (x < a[i]) ans++;
        }

        // Last element
        if (g[n - 2] < a[n - 1]) ans++;

        cout << ans << '\n';
    }

    return 0;
}