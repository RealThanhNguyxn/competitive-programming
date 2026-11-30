#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<int> a(n + 1), b(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= n; i++) cin >> b[i];

        const int INF = n + 1;

        vector<int> nextPos(n + 2, INF);
        vector<char> isGood(n + 2, 0);
        vector<int> dp(n + 2, INF);

        auto getBad = [&](int x) -> int {
            if (x > n) return INF;

            int q = nextPos[x];
            if (q == INF) return INF;

            if (!isGood[x]) return q;
            return dp[q];
        };

        long long ans = 0;

        for (int pos = n; pos >= 0; pos--) {
            if (pos <= n - 1) {
                int bad = getBad(1);
                ans += bad - (pos + 1);
            }

            if (pos >= 1) {
                if (a[pos] == b[pos]) {
                    dp[pos] = getBad(a[pos] + 1);

                    nextPos[a[pos]] = pos;
                    isGood[a[pos]] = 1;
                } else {
                    nextPos[a[pos]] = pos;
                    isGood[a[pos]] = 0;

                    nextPos[b[pos]] = pos;
                    isGood[b[pos]] = 0;
                }
            }
        }

        cout << ans << '\n';
    }

    return 0;
}