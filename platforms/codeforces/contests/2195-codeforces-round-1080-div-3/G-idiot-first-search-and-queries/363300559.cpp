#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    const int LOG = 20; // 2^19 > 3e5

    while (T--) {
        int n, q;
        cin >> n >> q;

        // Vertices in input are 1..n. We reindex to 0..n-1.
        // 0 in input means "no child" -> -1 after shift.
        vector<int> L(n), R(n), P(n);
        for (int i = 0; i < n; i++) P[i] = i;

        for (int i = 0; i < n; i++) {
            int li, ri;
            cin >> li >> ri;
            li--; ri--;
            L[i] = li;
            R[i] = ri;
            if (L[i] != -1) {
                P[L[i]] = i;
                P[R[i]] = i;
            }
        }

        int root = 0; // original vertex 1

        // 1) Compute sub[x] via iterative postorder
        vector<long long> sub(n, 0);
        vector<pair<int,int>> st;
        st.reserve(n * 2);
        st.push_back({root, 0});
        while (!st.empty()) {
            auto [v, vis] = st.back();
            st.pop_back();
            if (!vis) {
                st.push_back({v, 1});
                if (L[v] != -1) {
                    st.push_back({R[v], 0});
                    st.push_back({L[v], 0});
                }
            } else {
                if (L[v] == -1) sub[v] = 1;
                else sub[v] = sub[L[v]] + sub[R[v]] + 3;
            }
        }

        // pref initially = sub, then propagated top-down
        vector<long long> pref = sub;

        // 2) Build lift table, tin[], and euler[] with an explicit stack (no recursion)
        vector<array<int, LOG>> lift(n);
        vector<long long> tin(n, 0);

        vector<int> euler;
        euler.reserve((size_t)sub[root]);

        // initialize root lifting
        lift[root][0] = root; // parent of "root(=1)" is outside (vertex 0), we keep it self-loop
        for (int j = 1; j < LOG; j++) lift[root][j] = lift[lift[root][j-1]][j-1];

        struct Frame { int v, state; }; // state: 0 enter, 1 after left, 2 after right
        vector<Frame> dfs;
        dfs.reserve(n);
        dfs.push_back({root, 0});

        while (!dfs.empty()) {
            Frame &fr = dfs.back();
            int v = fr.v;

            if (fr.state == 0) {
                tin[v] = (long long)euler.size();

                if (L[v] == -1) {
                    euler.push_back(v);
                    dfs.pop_back();
                    continue;
                }

                // propagate pref down
                pref[L[v]] += pref[v];
                pref[R[v]] += pref[v];

                // Euler: push v, go left
                euler.push_back(v);

                fr.state = 1;

                int c = L[v];
                lift[c][0] = v;
                for (int j = 1; j < LOG; j++) lift[c][j] = lift[lift[c][j-1]][j-1];
                dfs.push_back({c, 0});
            }
            else if (fr.state == 1) {
                // came back from left, push v, go right
                euler.push_back(v);

                fr.state = 2;

                int c = R[v];
                lift[c][0] = v;
                for (int j = 1; j < LOG; j++) lift[c][j] = lift[lift[c][j-1]][j-1];
                dfs.push_back({c, 0});
            }
            else {
                // came back from right, push v and finish
                euler.push_back(v);
                dfs.pop_back();
            }
        }

        // 3) Answer queries
        while (q--) {
            int v;
            long long k;
            cin >> v >> k;
            v--; // to 0..n-1

            int w = v;
            for (int j = LOG - 1; j >= 0; j--) {
                int anc = lift[w][j];
                if (pref[v] - pref[anc] <= k) w = anc;
            }

            k -= (pref[v] - pref[w]);
            int ans = euler[(size_t)tin[w] + (size_t)k];

            cout << (ans + 1) << (q ? ' ' : '\n');
        }
    }

    return 0;
}
