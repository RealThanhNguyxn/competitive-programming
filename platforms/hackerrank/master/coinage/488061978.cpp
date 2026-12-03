#include <bits/stdc++.h>
using namespace std;

int solve(int n, vector<int> coins) {
    const int denominations[4] = {1, 2, 5, 10};
    vector<long long> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 0; i < 4; ++i) {
        int d = denominations[i];
        int limit = coins[i];
        vector<long long> next_dp(n + 1, 0);
        for (int residue = 0; residue < d; ++residue) {
            long long window = 0;
            for (int sum = residue, used = 0; sum <= n; sum += d, ++used) {
                window += dp[sum];
                if (used > limit) window -= dp[sum - (limit + 1) * d];
                next_dp[sum] = window;
            }
        }
        dp.swap(next_dp);
    }
    return (int)dp[n];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        cin >> n;
        vector<int> coins(4);
        for (int i = 0; i < 4; ++i) cin >> coins[i];
        cout << solve(n, coins) << '\n';
    }
    return 0;
}
