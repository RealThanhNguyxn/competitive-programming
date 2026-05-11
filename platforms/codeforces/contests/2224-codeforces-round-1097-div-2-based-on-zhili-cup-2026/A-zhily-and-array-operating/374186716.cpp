#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<ll> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }

        ll best = 0;
        int ans = 0;

        for (int i = n - 1; i >= 0; i--) {
            best = a[i] + max(0LL, best);

            if (best > 0) {
                ans++;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}