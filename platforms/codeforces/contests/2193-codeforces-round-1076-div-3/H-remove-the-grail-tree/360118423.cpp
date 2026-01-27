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
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) {
            long long x;
            cin >> x;
            a[i] = int(x & 1LL);
        }

        vector<vector<int>> onesAdj(n + 1);   // edges between 1-vertices
        vector<vector<int>> zeroNbr(n + 1);   // for a 1-vertex: adjacent 0-vertices
        vector<int> cnt(n + 1, 0);            // number of adjacent 1-vertices

        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;

            cnt[u] += a[v];
            cnt[v] += a[u];

            if (a[u] == 1 && a[v] == 1) {
                onesAdj[u].push_back(v);
                onesAdj[v].push_back(u);
            } else if (a[u] == 1 && a[v] == 0) {
                zeroNbr[u].push_back(v);
            } else if (a[u] == 0 && a[v] == 1) {
                zeroNbr[v].push_back(u);
            }
        }

        // 0-vertex with no adjacent 1 => impossible
        for (int i = 1; i <= n; i++) {
            if (a[i] == 0 && cnt[i] == 0) {
                cout << "NO\n";
                goto next_case;
            }
        }

        {
            vector<int> parent(n + 1, -1);
            vector<int> sub(n + 1, 0);
            vector<int> indeg(n + 1, 0);
            vector<vector<int>> out(n + 1); // oriented edges in ones-forest

            // build orientation per 1-component, and check component size is odd
            for (int root = 1; root <= n; root++) {
                if (a[root] == 0) continue;
                if (parent[root] != -1) continue;

                parent[root] = 0;
                vector<int> order;
                order.reserve(64);

                stack<int> st;
                st.push(root);

                while (!st.empty()) {
                    int v = st.top();
                    st.pop();
                    order.push_back(v);
                    for (int to : onesAdj[v]) {
                        if (to == parent[v]) continue;
                        if (parent[to] != -1) continue;
                        parent[to] = v;
                        st.push(to);
                    }
                }

                // subtree sizes (postorder)
                for (int i = (int)order.size() - 1; i >= 0; i--) {
                    int v = order[i];
                    int s = 1;
                    for (int to : onesAdj[v]) {
                        if (parent[to] == v) s += sub[to];
                    }
                    sub[v] = s;
                }

                if ((sub[root] & 1) == 0) {
                    cout << "NO\n";
                    goto next_case;
                }

                // orient edges using subtree parity
                for (int v : order) {
                    if (v == root) continue;
                    int p = parent[v];
                    if ((sub[v] & 1) == 0) {
                        // v subtree even => v -> p
                        out[v].push_back(p);
                        indeg[p]++;
                    } else {
                        // v subtree odd  => p -> v (component size is odd)
                        out[p].push_back(v);
                        indeg[v]++;
                    }
                }
            }

            vector<int> ans;
            ans.reserve(n);

            vector<char> zero_done(n + 1, false);

            // output zeros with odd initial cnt first
            for (int i = 1; i <= n; i++) {
                if (a[i] == 0 && (cnt[i] & 1)) {
                    ans.push_back(i);
                    zero_done[i] = true;
                }
            }

            queue<int> q;
            for (int i = 1; i <= n; i++) {
                if (a[i] == 1 && indeg[i] == 0) q.push(i);
            }

            while (!q.empty()) {
                int v = q.front(); q.pop();
                ans.push_back(v);

                // after removing this 1-vertex, any adjacent pending 0-vertex becomes removable now
                for (int z : zeroNbr[v]) {
                    if (!zero_done[z]) {
                        ans.push_back(z);
                        zero_done[z] = true;
                    }
                }

                for (int to : out[v]) {
                    if (--indeg[to] == 0) q.push(to);
                }
            }

            if ((int)ans.size() != n) {
                // should not happen if logic is correct, but keep safe
                cout << "NO\n";
            } else {
                cout << "YES\n";
                for (int i = 0; i < n; i++) {
                    cout << ans[i] << (i + 1 == n ? '\n' : ' ');
                }
            }
        }

    next_case:
        continue;
    }
    return 0;
}
