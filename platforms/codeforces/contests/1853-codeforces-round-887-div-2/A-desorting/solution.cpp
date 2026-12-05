#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        long long ans = LLONG_MAX;
        bool already = false;
        for (int i = 0; i + 1 < n; i++) {
            long long d = a[i+1] - a[i];
            if (d < 0) already = true;
            else ans = min(ans, d / 2 + 1);
        }
        if (already) cout << 0 << "\n";
        else cout << ans << "\n";
    }
    return 0;
}