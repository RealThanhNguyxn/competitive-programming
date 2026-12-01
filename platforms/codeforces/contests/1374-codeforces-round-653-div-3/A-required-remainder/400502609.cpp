#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long x, y, n;
        cin >> x >> y >> n;
        long long ans = n - ((n - y) % x);
        cout << ans << "\n";
    }
    return 0;
}