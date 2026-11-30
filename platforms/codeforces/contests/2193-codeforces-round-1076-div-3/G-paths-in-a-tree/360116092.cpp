#include <bits/stdc++.h>
using namespace std;

static inline int ask(int a, int b) {
    cout << "? " << a << ' ' << b << endl; // endl flushes
    int res;
    if (!(cin >> res)) exit(0);
    if (res == -1) exit(0);
    return res;
}

static inline void answer(int v) {
    cout << "! " << v << endl; // flush
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vector<int>> g(n + 1);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        // DFS preorder (iterative)
        vector<int> order;
        order.reserve(n);
        vector<int> parent(n + 1, 0);
        stack<int> st;
        st.push(1);
        parent[1] = -1;

        while (!st.empty()) {
            int v = st.top();
            st.pop();
            order.push_back(v);
            // push children (reverse just for determinism)
            for (int i = (int)g[v].size() - 1; i >= 0; --i) {
                int to = g[v][i];
                if (to == parent[v]) continue;
                parent[to] = v;
                st.push(to);
            }
        }

        // Pair consecutive in DFS order: (0,1), (2,3), ...
        for (int i = 0; i + 1 < (int)order.size(); i += 2) {
            int a = order[i];
            int b = order[i + 1];

            if (ask(a, b) == 1) {
                if (ask(a, a) == 1) answer(a);
                else answer(b);
                goto next_case;
            }
        }

        // If not found, n must be odd (or interactor would be inconsistent)
        answer(order.back());

    next_case:
        ;
    }
    return 0;
}
