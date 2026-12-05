#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, s;
    cin >> n >> s;

    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    const int INF = 1e9;

    vector<int> dp(s + 1, -1);
    dp[0] = INF; // empty subset

    int ans = INF;

    for (int i = 0; i < n; i++) {
        int x = a[i];

        for (int sum = s; sum >= x; --sum) {
            if (dp[sum - x] == -1) continue;

            int cand = min(dp[sum - x], i); // earliest chosen index after adding i
            if (cand > dp[sum]) dp[sum] = cand;

            if (sum == s) {
                ans = min(ans, i - cand + 1);
            }
        }
    }

    cout << (ans == INF ? -1 : ans) << "\n";
    return 0;
}
