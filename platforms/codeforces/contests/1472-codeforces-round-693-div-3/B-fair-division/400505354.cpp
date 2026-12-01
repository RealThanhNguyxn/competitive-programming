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
        int sum = 0;
        for (int i = 0; i < n; i++) { cin >> a[i]; sum += a[i]; }
        if (sum % 2 != 0) {
            cout << "NO\n";
            continue;
        }
        int target = sum / 2;
        vector<int> dp(target + 1, 0);
        dp[0] = 1;
        for (int x : a) {
            for (int s = target; s >= x; s--) dp[s] = dp[s] || dp[s - x];
        }
        cout << (dp[target] ? "YES\n" : "NO\n");
    }
    return 0;
}