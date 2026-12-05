#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        string a, b;
        cin >> a >> b;

        const int INF = 1e9;
        vector<int> dp(n + 1, INF);
        dp[0] = 0;

        for (int i = 0; i < n; i++) {
            // Vertical domino in column i
            int costV = (a[i] != b[i]);
            dp[i + 1] = min(dp[i + 1], dp[i] + costV);

            // Two horizontal dominoes covering columns i and i + 1
            if (i + 1 < n) {
                int costH = (a[i] != a[i + 1]) + (b[i] != b[i + 1]);
                dp[i + 2] = min(dp[i + 2], dp[i] + costH);
            }
        }

        cout << dp[n] << '\n';
    }

    return 0;
}