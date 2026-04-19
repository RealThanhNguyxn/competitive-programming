#include <bits/stdc++.h>
using namespace std;

static const double INF = 1e100;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    cout << fixed << setprecision(12);

    while (T--) {
        int n;
        cin >> n;
        string s;
        cin >> s;
        s = " " + s; // 1-indexed

        vector<vector<int>> g(n + 1);
        for (int i = 0; i < n - 1; ++i) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        vector<int> deg(n + 1);
        for (int i = 1; i <= n; ++i) deg[i] = (int)g[i].size();

        vector<int> isBlack(n + 1, 0);
        for (int i = 1; i <= n; ++i) isBlack[i] = (s[i] == '0');

        vector<int> redAdj(n + 1, 0);
        vector<vector<int>> bg(n + 1); // black-only graph

        for (int v = 1; v <= n; ++v) {
            if (!isBlack[v]) continue;
            for (int to : g[v]) {
                if (isBlack[to]) bg[v].push_back(to);
                else redAdj[v]++;
            }
        }

        vector<int> vis(n + 1, 0);
        vector<double> dp0(n + 1, INF), dp1(n + 1, INF);

        double answer = 0.0;

        for (int root = 1; root <= n; ++root) {
            if (!isBlack[root] || vis[root]) continue;

            // Get this black component and a parent/order for postorder DP
            vector<int> parent(n + 1, -1);
            vector<int> order;
            order.reserve(64);

            stack<int> st;
            st.push(root);
            vis[root] = 1;
            parent[root] = 0;

            while (!st.empty()) {
                int v = st.top();
                st.pop();
                order.push_back(v);
                for (int to : bg[v]) {
                    if (to == parent[v]) continue;
                    if (vis[to]) continue;
                    vis[to] = 1;
                    parent[to] = v;
                    st.push(to);
                }
            }

            reverse(order.begin(), order.end());

            for (int v : order) {
                double sumDp1 = 0.0;
                vector<double> extra;

                for (int to : bg[v]) {
                    if (parent[to] == v) {
                        sumDp1 += dp1[to];
                        if (dp0[to] < INF / 2) {
                            extra.push_back(dp0[to] - dp1[to]);
                        }
                    }
                }

                sort(extra.begin(), extra.end());

                vector<double> pref(extra.size() + 1, 0.0);
                for (int i = 0; i < (int)extra.size(); ++i) {
                    pref[i + 1] = pref[i] + extra[i];
                }

                // dp1[v]: parent is red
                dp1[v] = INF;
                for (int k = 0; k <= (int)extra.size(); ++k) {
                    double cur = sumDp1 + pref[k] +
                                 1.0 * deg[v] / (redAdj[v] + 1 + k);
                    dp1[v] = min(dp1[v], cur);
                }

                // dp0[v]: parent is not red
                dp0[v] = INF;
                for (int k = 0; k <= (int)extra.size(); ++k) {
                    int redCnt = redAdj[v] + k;
                    if (redCnt == 0) continue;
                    double cur = sumDp1 + pref[k] +
                                 1.0 * deg[v] / redCnt;
                    dp0[v] = min(dp0[v], cur);
                }
            }

            answer += dp0[root];
        }

        cout << answer << '\n';
    }

    return 0;
}