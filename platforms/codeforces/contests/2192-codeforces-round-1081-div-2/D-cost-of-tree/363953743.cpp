#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        vector<int64> a(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];

        vector<vector<int>> g(n + 1);
        for (int i = 0; i < n - 1; ++i) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        // Root tree at 1 (iterative DFS to avoid recursion stack issues)
        vector<int> parent(n + 1, 0), depth(n + 1, 0), order;
        order.reserve(n);

        stack<int> st;
        st.push(1);
        parent[1] = -1;

        while (!st.empty()) {
            int u = st.top();
            st.pop();
            order.push_back(u);
            for (int v : g[u]) {
                if (v == parent[u]) continue;
                parent[v] = u;
                depth[v] = depth[u] + 1;
                st.push(v);
            }
        }

        vector<vector<int>> children(n + 1);
        for (int v = 2; v <= n; ++v) {
            children[parent[v]].push_back(v);
        }

        vector<int64> sum(n + 1, 0), base(n + 1, 0), best(n + 1, 0);
        vector<int> mxDepth(n + 1, 0);

        // Postorder
        for (int i = n - 1; i >= 0; --i) {
            int u = order[i];

            sum[u] = a[u];
            base[u] = 0;
            mxDepth[u] = depth[u];

            // First pass: compute sum/base/mxDepth
            for (int v : children[u]) {
                sum[u] += sum[v];
                base[u] += base[v] + sum[v];
                mxDepth[u] = max(mxDepth[u], mxDepth[v]);
            }

            int64 ans = base[u];

            // Top 2 maximum mxDepth among children (for excluding one child quickly)
            int best1Depth = -1, best1Child = -1;
            int best2Depth = -1, best2Child = -1;

            for (int v : children[u]) {
                if (mxDepth[v] > best1Depth) {
                    best2Depth = best1Depth;
                    best2Child = best1Child;
                    best1Depth = mxDepth[v];
                    best1Child = v;
                } else if (mxDepth[v] > best2Depth) {
                    best2Depth = mxDepth[v];
                    best2Child = v;
                }
            }

            // Second pass: transitions for best[u]
            for (int v : children[u]) {
                // Operation is inside subtree(v)
                ans = max(ans, base[u] - base[v] + best[v]);

                // Operation cuts edge (u, v), move subtree(v) to deepest node outside subtree(v)
                int deepestOutside = depth[u];
                if (best1Child != v) deepestOutside = max(deepestOutside, best1Depth);
                else deepestOutside = max(deepestOutside, best2Depth);

                int64 gain = sum[v] * (int64)(deepestOutside - depth[u]);
                ans = max(ans, base[u] + gain);
            }

            best[u] = ans;
        }

        for (int i = 1; i <= n; ++i) {
            if (i > 1) cout << ' ';
            cout << best[i];
        }
        cout << '\n';
    }

    return 0;
}