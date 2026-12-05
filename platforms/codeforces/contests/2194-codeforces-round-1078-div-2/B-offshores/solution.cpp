#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        long long x, y;
        cin >> n >> x >> y;
        vector<long long> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        long long T = 0;
        vector<long long> f(n);
        for (int i = 0; i < n; i++) {
            f[i] = a[i] / x;
            T += f[i];
        }

        long long ans = 0;
        for (int i = 0; i < n; i++) {
            long long cand = a[i] + y * (T - f[i]);
            ans = max(ans, cand);
        }
        cout << ans << "\n";
    }
    return 0;
}
