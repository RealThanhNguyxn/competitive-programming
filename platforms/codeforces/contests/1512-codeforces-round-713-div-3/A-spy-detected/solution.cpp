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
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        int ans = -1;
        if (a[0] == a[1]) {
            for (int i = 0; i < n; i++) if (a[i] != a[0]) ans = i + 1;
        } else if (a[0] == a[2]) {
            ans = 2;
        } else {
            ans = 1;
        }
        cout << ans << "\n";
    }
    return 0;
}