#include <bits/stdc++.h>
using namespace std;

static const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, k, v;
        cin >> n >> k >> v;

        vector<vector<int>> g(n + 1);
        for (int i = 0; i < n - 1; ++i) {
            int a, b;
            cin >> a >> b;
            g[a].push_back(b);
            g[b].push_back(a);
        }

        vector<int> parent(n + 1, 0), order;
        order.reserve(n);

        // Root the tree at v
        stack<int> st;
        st.push(v);
        parent[v] = -1;

        while (!st.empty()) {
            int x = st.top();
            st.pop();
            order.push_back(x);
            for (int y : g[x]) {
                if (y == parent[x]) continue;
                parent[y] = x;
                st.push(y);
            }
        }

        vector<int> dp(n + 1, INF);

        // Process children before parent
        for (int idx = n - 1; idx >= 0; --idx) {
            int x = order[idx];

            int l1 = INF, l2 = INF;
            for (int y : g[x]) {
                if (y == parent[x]) continue;
                int val = dp[y];
                if (val < l2) swap(l2, val);
                if (l2 < l1) swap(l1, l2);
            }

            if (l1 == INF) {
                // leaf
                dp[x] = 0;
            } else if (l2 == INF) {
                // exactly one child
                dp[x] = 1 + l1;
            } else {
                // at least two children
                if (l1 + l2 < k) dp[x] = 0;
                else dp[x] = 1 + l1;
            }
        }

        cout << (dp[v] == 0 ? "YES" : "NO") << '\n';
    }

    return 0;
}