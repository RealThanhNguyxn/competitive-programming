#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        vector<int> parent(n + 1, 0), a(n + 1, 0);
        vector<vector<int>> children(n + 1);

        for (int i = 2; i <= n; ++i) {
            cin >> parent[i];
            children[parent[i]].push_back(i);
        }
        for (int i = 2; i <= n; ++i) {
            cin >> a[i];
        }

        vector<pii> dp(n + 1, {0, 0});
        const int INF = 1e9;

        for (int v = n; v >= 1; --v) {
            if (children[v].empty()) {
                dp[v] = {0, 0};
                continue;
            }

            pii best = {INF, INF};
            for (int to : children[v]) {
                pii cur = dp[to];
                if (a[to] == 1) cur.first++;      // human
                else if (a[to] == 2) cur.second++; // robot
                best = min(best, cur); // lexicographic min
            }
            dp[v] = best;
        }

        int v = 1;
        while (!children[v].empty()) {
            for (int to : children[v]) {
                pii cur = dp[to];
                if (a[to] == 1) cur.first++;
                else if (a[to] == 2) cur.second++;

                if (cur == dp[v]) {
                    v = to;
                    break;
                }
            }
        }

        cout << v << '\n';
    }

    return 0;
}