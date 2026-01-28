#include <bits/stdc++.h>
using namespace std;

static const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<char> present(n + 1, 0);
        for (int i = 0; i < n; i++) {
            int x; cin >> x;
            present[x] = 1;
        }

        // Build list of allowed divisors for each x using a flat linked-list structure
        vector<int> head(n + 1, -1);
        vector<int> to;  to.reserve((int)(n * 12.0) + 5);
        vector<int> nxt; nxt.reserve((int)(n * 12.0) + 5);
        int ptr = 0;

        for (int d = 2; d <= n; d++) if (present[d]) {
            for (int m = d; m <= n; m += d) {
                to.push_back(d);
                nxt.push_back(head[m]);
                head[m] = ptr++;
            }
        }

        vector<int> dp(n + 1, INF);
        dp[1] = 0;
        for (int x = 2; x <= n; x++) {
            int best = INF;
            for (int e = head[x]; e != -1; e = nxt[e]) {
                int d = to[e];
                int prev = x / d;            // < x because d>=2
                if (dp[prev] + 1 < best) best = dp[prev] + 1;
            }
            dp[x] = best;
        }

        // Output answers for i=1..n
        string out;
        out.reserve(n * 3);
        for (int i = 1; i <= n; i++) {
            int ans;
            if (i == 1) ans = present[1] ? 1 : -1;      // must pick at least one element
            else ans = (dp[i] >= INF/2 ? -1 : dp[i]);

            out += to_string(ans);
            out.push_back(i == n ? '\n' : ' ');
        }
        cout << out;
    }
    return 0;
}
