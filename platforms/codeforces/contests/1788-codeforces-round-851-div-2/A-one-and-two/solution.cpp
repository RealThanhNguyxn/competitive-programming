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
        int total = 0;
        for (int i = 0; i < n; i++) { cin >> a[i]; if (a[i] == 2) total++; }
        if (total % 2 != 0) {
            cout << -1 << "\n";
            continue;
        }
        int target = total / 2;
        int pref = 0;
        int ans = -1;
        for (int i = 0; i < n - 1; i++) {
            if (a[i] == 2) pref++;
            if (pref == target) { ans = i + 1; break; }
        }
        cout << ans << "\n";
    }
    return 0;
}