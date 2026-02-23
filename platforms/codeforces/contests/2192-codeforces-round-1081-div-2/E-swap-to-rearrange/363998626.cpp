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

        vector<int> a(n + 1), b(n + 1);
        vector<int> deg(n + 1, 0);

        for (int i = 1; i <= n; ++i) {
            cin >> a[i];
            deg[a[i]]++;
        }
        for (int i = 1; i <= n; ++i) {
            cin >> b[i];
            deg[b[i]]++;
        }

        bool ok = true;
        for (int v = 1; v <= n; ++v) {
            if (deg[v] & 1) {
                ok = false;
                break;
            }
        }

        if (!ok) {
            cout << -1 << '\n';
            continue;
        }

        // Build undirected multigraph on values [1..n]
        // Edge i connects a[i] and b[i]
        vector<vector<pair<int,int>>> g(n + 1);
        g.reserve(n + 1);

        for (int i = 1; i <= n; ++i) {
            g[a[i]].push_back({b[i], i});
            g[b[i]].push_back({a[i], i}); // works for self-loop too (added twice)
        }

        vector<int> ptr(n + 1, 0);
        vector<char> used(n + 1, 0);
        vector<char> needSwap(n + 1, 0);

        // Iterative Hierholzer on each component
        vector<int> st;
        st.reserve(n + 5);

        for (int s = 1; s <= n; ++s) {
            while (ptr[s] < (int)g[s].size() && used[g[s][ptr[s]].second]) ptr[s]++;
            if (ptr[s] == (int)g[s].size()) continue;

            st.clear();
            st.push_back(s);

            while (!st.empty()) {
                int v = st.back();

                while (ptr[v] < (int)g[v].size() && used[g[v][ptr[v]].second]) ptr[v]++;

                if (ptr[v] == (int)g[v].size()) {
                    st.pop_back();
                    continue;
                }

                auto [to, id] = g[v][ptr[v]++];
                if (used[id]) continue;

                used[id] = 1;

                // We orient edge id as v -> to.
                // Original orientation is a[id] -> b[id].
                // If start endpoint differs from a[id], we need to swap.
                needSwap[id] = (v != a[id]);

                st.push_back(to);
            }
        }

        vector<int> ans;
        ans.reserve(n);
        for (int i = 1; i <= n; ++i) {
            if (needSwap[i]) ans.push_back(i);
        }

        cout << ans.size() << '\n';
        for (int i = 0; i < (int)ans.size(); ++i) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }

    return 0;
}