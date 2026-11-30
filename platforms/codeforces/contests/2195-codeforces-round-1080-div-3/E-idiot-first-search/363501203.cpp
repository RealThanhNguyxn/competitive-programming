#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        // We remove vertex 0 (the sink). Map original vertices 1..n -> 0..n-1.
        vector<int> L(n, -1), R(n, -1);

        for (int i = 0; i < n; i++) {
            int li, ri;
            cin >> li >> ri;
            if (li == 0 && ri == 0) {
                L[i] = R[i] = -1; // leaf
            } else {
                L[i] = li - 1;
                R[i] = ri - 1;
            }
        }

        // Build a preorder (parent-before-children) list starting from new root = 0 (original vertex 1)
        vector<int> order;
        order.reserve(n);
        stack<int> st;
        st.push(0);
        while (!st.empty()) {
            int v = st.top();
            st.pop();
            order.push_back(v);
            if (L[v] != -1) {
                // push children
                st.push(R[v]);
                st.push(L[v]);
            }
        }

        // dp[v] will first store subtree-time f(v): time to go from v to parent with blank marks in subtree(v)
        vector<long long> dp(n, 0);

        // Postorder via reversed preorder list
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            int v = order[i];
            if (L[v] == -1) {
                dp[v] = 1; // leaf: one move to parent
            } else {
                dp[v] = (dp[L[v]] + dp[R[v]] + 3) % MOD;
            }
        }

        // Now convert to total time to reach sink:
        // total(child) = f(child) + total(parent)
        // We can reuse dp as total by pushing parent's dp into children in preorder.
        for (int v : order) {
            if (L[v] == -1) continue;
            dp[L[v]] += dp[v];
            if (dp[L[v]] >= MOD) dp[L[v]] -= MOD;
            dp[R[v]] += dp[v];
            if (dp[R[v]] >= MOD) dp[R[v]] -= MOD;
        }

        for (int i = 0; i < n; i++) {
            cout << dp[i] << (i + 1 == n ? '\n' : ' ');
        }
    }
    return 0;
}
