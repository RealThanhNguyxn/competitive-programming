#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) {
        return 0;
    }
    vector<int> c(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> c[i];
    }
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u = 0;
        int v = 0;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(n + 1, 0);
    vector<int> depth(n + 1, 0);
    vector<int> tin(n + 1, 0);
    vector<int> tout(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    vector<int> stack;
    stack.push_back(1);
    parent[1] = -1;
    int timer = 0;
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        tin[u] = ++timer;
        order.push_back(u);
        for (int i = (int)adj[u].size() - 1; i >= 0; i--) {
            int v = adj[u][i];
            if (v == parent[u]) {
                continue;
            }
            parent[v] = u;
            depth[v] = depth[u] + 1;
            stack.push_back(v);
        }
    }
    vector<int> subSize(n + 1, 1);
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        for (int v : adj[u]) {
            if (parent[v] == u) {
                subSize[u] += subSize[v];
            }
        }
        tout[u] = tin[u] + subSize[u] - 1;
    }
    vector<int> subXor(n + 1, 0);
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        int x = c[u];
        for (int v : adj[u]) {
            if (parent[v] == u) {
                x ^= subXor[v];
            }
        }
        subXor[u] = x;
    }
    int total = 0;
    for (int i = 1; i <= n; i++) {
        if (depth[i] % 2 == 1) {
            total ^= c[i];
        }
    }
    int q = 0;
    cin >> q;
    for (int i = 0; i < q; i++) {
        int u = 0;
        int v = 0;
        cin >> u >> v;
        bool inSub = tin[v] >= tin[u] && tin[v] <= tout[u];
        if (inSub) {
            cout << "INVALID\n";
            continue;
        }
        int delta = (depth[v] + 1) - depth[u];
        int cur = total;
        if (delta % 2 != 0) {
            cur ^= subXor[u];
        }
        if (cur != 0) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */   
    return 0;
}
