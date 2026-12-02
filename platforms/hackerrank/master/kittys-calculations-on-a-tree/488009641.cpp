#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const long long MOD = 1000000007LL;
    int n;
    int q;
    if (!(cin >> n >> q)) {
        return 0;
    }
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int x;
        int y;
        cin >> x >> y;
        x--;
        y--;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    const int LOG = 20;
    vector<vector<int>> up(LOG, vector<int>(n, 0));
    vector<int> depth(n, 0);
    vector<int> tin(n, 0);
    vector<int> tout(n, 0);
    int timer = 0;
    vector<int> stackNode;
    vector<int> stackParent;
    vector<int> stackState;
    stackNode.push_back(0);
    stackParent.push_back(0);
    stackState.push_back(0);
    up[0][0] = 0;
    depth[0] = 0;
    while (!stackNode.empty()) {
        int u = stackNode.back();
        int p = stackParent.back();
        int state = stackState.back();
        stackNode.pop_back();
        stackParent.pop_back();
        stackState.pop_back();
        if (state == 0) {
            tin[u] = timer;
            timer++;
            stackNode.push_back(u);
            stackParent.push_back(p);
            stackState.push_back(1);
            for (int i = (int)adj[u].size() - 1; i >= 0; i--) {
                int v = adj[u][i];
                if (v != p) {
                    depth[v] = depth[u] + 1;
                    up[0][v] = u;
                    stackNode.push_back(v);
                    stackParent.push_back(u);
                    stackState.push_back(0);
                }
            }
        } else {
            tout[u] = timer - 1;
        }
    }
    for (int k = 1; k < LOG; k++) {
        for (int i = 0; i < n; i++) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }
    auto isAncestor = [&](int u, int v) {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    };
    auto lca = [&](int u, int v) -> int {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }
        int diff = depth[u] - depth[v];
        for (int k = 0; k < LOG; k++) {
            if (diff & (1 << k)) {
                u = up[k][u];
            }
        }
        if (u == v) {
            return u;
        }
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        }
        return up[0][u];
    };
    vector<int> seen(n, 0);
    int curMark = 1;
    for (int qi = 0; qi < q; qi++) {
        int k;
        cin >> k;
        vector<int> pts(k);
        for (int i = 0; i < k; i++) {
            int x;
            cin >> x;
            pts[i] = x - 1;
        }
        if (k < 2) {
            cout << 0 << endl;
            continue;
        }
        for (int i = 0; i < k; i++) {
            seen[pts[i]] = curMark;
        }
        sort(pts.begin(), pts.end(), [&](int a, int b) {
            return tin[a] < tin[b];
        });
        vector<int> all;
        all.reserve(2 * k);
        for (int i = 0; i < k; i++) {
            all.push_back(pts[i]);
        }
        for (int i = 0; i + 1 < k; i++) {
            all.push_back(lca(pts[i], pts[i + 1]));
        }
        sort(all.begin(), all.end(), [&](int a, int b) {
            return tin[a] < tin[b];
        });
        all.erase(unique(all.begin(), all.end()), all.end());
        int m = (int)all.size();
        vector<vector<int>> virtChild(m);
        vector<vector<int>> virtLen(m);
        vector<int> st;
        for (int i = 0; i < m; i++) {
            int node = all[i];
            while (!st.empty() && !isAncestor(all[st.back()], node)) {
                st.pop_back();
            }
            if (!st.empty()) {
                int pIdx = st.back();
                int pNode = all[pIdx];
                int len = depth[node] - depth[pNode];
                virtChild[pIdx].push_back(i);
                virtLen[pIdx].push_back(len);
            }
            st.push_back(i);
        }
        long long totalSum = 0;
        for (int i = 0; i < k; i++) {
            totalSum = (totalSum + (pts[i] + 1)) % MOD;
        }
        vector<int> order2;
        order2.reserve(m);
        vector<int> stack2;
        stack2.push_back(0);
        while (!stack2.empty()) {
            int idx = stack2.back();
            stack2.pop_back();
            order2.push_back(idx);
            for (int i = 0; i < (int)virtChild[idx].size(); i++) {
                stack2.push_back(virtChild[idx][i]);
            }
        }
        vector<long long> subSum(m, 0);
        long long ans = 0;
        for (int i = (int)order2.size() - 1; i >= 0; i--) {
            int idx = order2[i];
            long long s = 0;
            if (seen[all[idx]] == curMark) {
                s = (all[idx] + 1) % MOD;
            }
            for (int j = 0; j < (int)virtChild[idx].size(); j++) {
                int child = virtChild[idx][j];
                int len = virtLen[idx][j];
                long long sub = subSum[child];
                s = (s + sub) % MOD;
                long long rest = (totalSum - sub + MOD) % MOD;
                ans = (ans + (long long)len * sub % MOD * rest) % MOD;
            }
            subSum[idx] = s;
        }
        cout << ans << endl;
        curMark++;
    }    return 0;
}
