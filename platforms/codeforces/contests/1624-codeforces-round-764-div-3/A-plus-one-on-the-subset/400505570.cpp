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
        long long mn = LLONG_MAX, mx = LLONG_MIN;
        for (int i = 0; i < n; i++) {
            long long x; cin >> x;
            mn = min(mn, x);
            mx = max(mx, x);
        }
        cout << mx - mn << "\n";
    }
    return 0;
}