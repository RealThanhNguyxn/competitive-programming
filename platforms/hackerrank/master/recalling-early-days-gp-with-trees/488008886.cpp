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
    const long long MOD = 100711433LL;
    int n;
    long long R;
    if (!(cin >> n >> R)) {
        return 0;
    }
    long long Rmod = ((R % MOD) + MOD) % MOD;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int a;
        int b;
        cin >> a >> b;
        a--;
        b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    int U;
    int Q;
    cin >> U >> Q;
    struct Update {
        int i;
        int j;
        long long x;
    };
    vector<Update> updates(U);
    for (int i = 0; i < U; i++) {
        cin >> updates[i].i >> updates[i].j >> updates[i].x;
        updates[i].i--;
        updates[i].j--;
        updates[i].x = ((updates[i].x % MOD) + MOD) % MOD;
    }
    vector<pair<int, int>> queries(Q);
    for (int i = 0; i < Q; i++) {
        cin >> queries[i].first >> queries[i].second;
        queries[i].first--;
        queries[i].second--;
    }
    int LOG = 1;
    while ((1 << LOG) <= n) {
        LOG++;
    }
    vector<vector<int>> up(LOG, vector<int>(n, 0));
    vector<int> depth(n, 0);
    vector<int> parent(n, -1);
    vector<int> order;
    order.reserve(n);
    vector<int> stack;
    if (n > 0) {
        stack.push_back(0);
        parent[0] = 0;
        up[0][0] = 0;
    }
    while (!stack.empty()) {
        int node = stack.back();
        stack.pop_back();
        order.push_back(node);
        for (int i = 0; i < (int)adj[node].size(); i++) {
            int nb = adj[node][i];
            if (nb == parent[node]) {
                continue;
            }
            parent[nb] = node;
            depth[nb] = depth[node] + 1;
            up[0][nb] = node;
            stack.push_back(nb);
        }
    }
    for (int j = 1; j < LOG; j++) {
        for (int i = 0; i < n; i++) {
            up[j][i] = up[j - 1][up[j - 1][i]];
        }
    }
    auto lca = [&](int u, int v) {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }
        int diff = depth[u] - depth[v];
        for (int j = 0; j < LOG; j++) {
            if (diff & (1 << j)) {
                u = up[j][u];
            }
        }
        if (u == v) {
            return u;
        }
        for (int j = LOG - 1; j >= 0; j--) {
            if (up[j][u] != up[j][v]) {
                u = up[j][u];
                v = up[j][v];
            }
        }
        return up[0][u];
    };
    vector<long long> finalVal(n, 0);
    if (Rmod == 0) {
        for (int i = 0; i < U; i++) {
            finalVal[updates[i].i] = (finalVal[updates[i].i] + updates[i].x) % MOD;
        }
    } else {
        long long a0 = Rmod;
        long long b0 = MOD;
        long long x0 = 1;
        long long x1 = 0;
        long long aa = a0;
        long long bb = b0;
        while (bb != 0) {
            long long qq = aa / bb;
            long long tt = aa % bb;
            aa = bb;
            bb = tt;
            tt = x0 - qq * x1;
            x0 = x1;
            x1 = tt;
        }
        long long gcdv = aa;
        if (gcdv != 1) {
            for (int i = 0; i < U; i++) {
                int u = updates[i].i;
                int v = updates[i].j;
                int w = lca(u, v);
                long long cur = updates[i].x;
                int node = u;
                while (node != w) {
                    finalVal[node] = (finalVal[node] + cur) % MOD;
                    cur = cur * Rmod % MOD;
                    node = parent[node];
                }
                finalVal[w] = (finalVal[w] + cur) % MOD;
                cur = cur * Rmod % MOD;
                vector<int> downPath;
                node = v;
                while (node != w) {
                    downPath.push_back(node);
                    node = parent[node];
                }
                for (int k = (int)downPath.size() - 1; k >= 0; k--) {
                    finalVal[downPath[k]] = (finalVal[downPath[k]] + cur) % MOD;
                    cur = cur * Rmod % MOD;
                }
            }
        } else {
            long long invR = (x0 % MOD + MOD) % MOD;
            vector<long long> powR(2 * n + 5);
            vector<long long> invPow(2 * n + 5);
            powR[0] = 1;
            invPow[0] = 1;
            for (int i = 1; i <= 2 * n; i++) {                powR[i] = powR[i - 1] * Rmod % MOD;
                invPow[i] = invPow[i - 1] * invR % MOD;
            }
            vector<long long> diffUp(n, 0);
            vector<long long> diffDown(n, 0);
            for (int i = 0; i < U; i++) {
                int u = updates[i].i;
                int v = updates[i].j;
                long long x = updates[i].x;
                int w = lca(u, v);
                long long Cup = x * powR[depth[u]] % MOD;
                diffUp[u] = (diffUp[u] + Cup) % MOD;
                if (w != 0) {
                    int pw = parent[w];
                    diffUp[pw] = (diffUp[pw] - Cup) % MOD;
                }
                if (v != w) {
                    long long Cdown = x * powR[depth[u]] % MOD * invPow[2 * depth[w]] % MOD;
                    diffDown[v] = (diffDown[v] + Cdown) % MOD;
                    diffDown[w] = (diffDown[w] - Cdown) % MOD;
                }
            }
            vector<long long> subUp = diffUp;
            vector<long long> subDown = diffDown;
            for (int i = n - 1; i >= 0; i--) {
                int node = order[i];
                int p = parent[node];
                if (p != node) {
                    subUp[p] = (subUp[p] + subUp[node]) % MOD;
                    subDown[p] = (subDown[p] + subDown[node]) % MOD;
                }
            }
            for (int i = 0; i < n; i++) {
                long long val = (subUp[i] * invPow[depth[i]]) % MOD;
                val = (val + subDown[i] * powR[depth[i]]) % MOD;
                finalVal[i] = (val % MOD + MOD) % MOD;
            }
        }
    }
    vector<long long> pref(n, 0);
    for (int i = 0; i < n; i++) {
        int node = order[i];
        int p = parent[node];
        if (p == node) {
            pref[node] = finalVal[node];
        } else {
            pref[node] = (pref[p] + finalVal[node]) % MOD;
        }
    }
    for (int i = 0; i < Q; i++) {
        int u = queries[i].first;
        int v = queries[i].second;
        int w = lca(u, v);
        long long ans = (pref[u] + pref[v]) % MOD;
        ans = (ans - 2 * pref[w]) % MOD;
        ans = (ans + finalVal[w]) % MOD;
        ans = (ans % MOD + MOD) % MOD;
        cout << ans << "\n";
    }    return 0;
}
