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
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];

        vector<int> parent(n + 1, 0), L(n + 1, 0), R(n + 1, 0);

        vector<int> st;
        st.reserve(n);

        // Build max Cartesian tree (heap by value, inorder by index)
        for (int i = 1; i <= n; i++) {
            int last = 0;
            while (!st.empty() && a[st.back()] < a[i]) {
                last = st.back();
                st.pop_back();
            }
            if (!st.empty()) {
                parent[i] = st.back();
                R[st.back()] = i;
            }
            if (last) {
                parent[last] = i;
                L[i] = last;
            }
            st.push_back(i);
        }

        int root = 0;
        for (int i = 1; i <= n; i++) {
            if (parent[i] == 0) {
                root = i;
                break;
            }
        }

        vector<int> depth(n + 1, 0);
        int maxDepth = 0;

        vector<int> dfs;
        dfs.reserve(n);
        dfs.push_back(root);
        depth[root] = 1;

        while (!dfs.empty()) {
            int u = dfs.back();
            dfs.pop_back();
            maxDepth = max(maxDepth, depth[u]);

            if (L[u]) {
                depth[L[u]] = depth[u] + 1;
                dfs.push_back(L[u]);
            }
            if (R[u]) {
                depth[R[u]] = depth[u] + 1;
                dfs.push_back(R[u]);
            }
        }

        cout << (n - maxDepth) << "\n";
    }
    return 0;
}