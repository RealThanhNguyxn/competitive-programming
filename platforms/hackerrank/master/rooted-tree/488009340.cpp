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
    int e;
    int rootR;
    if (!(cin >> n >> e >> rootR)) {
        return 0;
    }
    rootR--;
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
    vector<int> parent(n, 0);
    vector<int> depth(n, 0);
    vector<int> heavy(n, -1);
    vector<int> sz(n, 1);
    vector<int> order;
    order.reserve(n);
    vector<int> stack1;
    stack1.push_back(rootR);
    parent[rootR] = rootR;
    depth[rootR] = 0;
    while (!stack1.empty()) {
        int u = stack1.back();
        stack1.pop_back();
        order.push_back(u);
        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i];
            if (v != parent[u]) {
                parent[v] = u;
                depth[v] = depth[u] + 1;
                stack1.push_back(v);
            }
        }
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        int maxSub = 0;
        for (int j = 0; j < (int)adj[u].size(); j++) {
            int v = adj[u][j];
            if (v != parent[u]) {
                sz[u] += sz[v];
                if (sz[v] > maxSub) {
                    maxSub = sz[v];
                    heavy[u] = v;
                }
            }
        }
    }
    vector<int> head(n, 0);
    vector<int> pos(n, 0);
    int curPos = 0;
    vector<int> stackNode;
    vector<int> stackHead;
    stackNode.push_back(rootR);
    stackHead.push_back(rootR);
    while (!stackNode.empty()) {
        int u = stackNode.back();
        int h = stackHead.back();
        stackNode.pop_back();
        stackHead.pop_back();
        int cur = u;
        while (cur != -1) {
            head[cur] = h;
            pos[cur] = curPos;
            curPos++;
            for (int i = 0; i < (int)adj[cur].size(); i++) {
                int v = adj[cur][i];
                if (v != parent[cur] && v != heavy[cur]) {
                    stackNode.push_back(v);
                    stackHead.push_back(v);
                }
            }
            cur = heavy[cur];
        }
    }
    vector<long long> depthArr(n);
    for (int i = 0; i < n; i++) {
        depthArr[pos[i]] = depth[i];
    }
    struct SegTree {
        int n;
        vector<long long> sum;
        vector<long long> lazyP;
        vector<long long> lazyQ;
        vector<long long> depthSum;
        long long MOD;
        SegTree() {
            n = 0;
            MOD = 1000000007LL;
        }
        void init(vector<long long> &depthArr, long long mod) {
            n = (int)depthArr.size();
            MOD = mod;
            sum.assign(4 * n, 0);
            lazyP.assign(4 * n, 0);
            lazyQ.assign(4 * n, 0);
            depthSum.assign(4 * n, 0);
            build(1, 0, n - 1, depthArr);
        }
        void build(int node, int l, int r, vector<long long> &depthArr) {
            if (l == r) {
                depthSum[node] = depthArr[l] % MOD;
                return;
            }
            int mid = (l + r) / 2;
            build(node * 2, l, mid, depthArr);
            build(node * 2 + 1, mid + 1, r, depthArr);
            depthSum[node] = (depthSum[node * 2] + depthSum[node * 2 + 1]) % MOD;
        }
        void apply(int node, int l, int r, long long p, long long q) {
            sum[node] = (sum[node] + p * (r - l + 1) + q * depthSum[node]) % MOD;
            lazyP[node] = (lazyP[node] + p) % MOD;
            lazyQ[node] = (lazyQ[node] + q) % MOD;
        }
        void push(int node, int l, int r) {
            if (lazyP[node] != 0 || lazyQ[node] != 0) {
                if (l != r) {
                    int mid = (l + r) / 2;
                    apply(node * 2, l, mid, lazyP[node], lazyQ[node]);
                    apply(node * 2 + 1, mid + 1, r, lazyP[node], lazyQ[node]);
                }
                lazyP[node] = 0;
                lazyQ[node] = 0;
            }
        }
        void rangeAdd(int node, int l, int r, int ql, int qr, long long p, long long q) {
            if (qr < l || r < ql) {
                return;
            }
            if (ql <= l && r <= qr) {
                apply(node, l, r, p, q);
                return;
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            rangeAdd(node * 2, l, mid, ql, qr, p, q);
            rangeAdd(node * 2 + 1, mid + 1, r, ql, qr, p, q);
            sum[node] = (sum[node * 2] + sum[node * 2 + 1]) % MOD;
        }
        void rangeAdd(int l, int r, long long p, long long q) {
            if (l > r) {
                return;
            }
            p %= MOD;
            if (p < 0) {
                p += MOD;
            }
            q %= MOD;
            if (q < 0) {
                q += MOD;
            }
            rangeAdd(1, 0, n - 1, l, r, p, q);
        }
        long long rangeSum(int node, int l, int r, int ql, int qr) {
            if (qr < l || r < ql) {
                return 0;
            }
            if (ql <= l && r <= qr) {
                return sum[node];
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            long long left = rangeSum(node * 2, l, mid, ql, qr);
            long long right = rangeSum(node * 2 + 1, mid + 1, r, ql, qr);
            return (left + right) % MOD;
        }
        long long rangeSum(int l, int r) {
            if (l > r) {
                return 0;
            }
            return rangeSum(1, 0, n - 1, l, r);
        }
    };
    SegTree seg;
    seg.init(depthArr, MOD);
    for (int i = 0; i < e; i++) {
        char type;
        cin >> type;
        if (type == 'U') {
            int t;
            long long v;
            long long k;
            cin >> t >> v >> k;
            t--;
            long long p = v - (long long)depth[t] * k;
            long long q = k;
            seg.rangeAdd(pos[t], pos[t] + sz[t] - 1, p, q);
        } else {
            int a;
            int b;
            cin >> a >> b;
            a--;
            b--;
            long long res = 0;
            int u = a;
            int v = b;
            while (head[u] != head[v]) {
                if (depth[head[u]] < depth[head[v]]) {
                    swap(u, v);
                }
                res = (res + seg.rangeSum(pos[head[u]], pos[u])) % MOD;
                u = parent[head[u]];
            }
            if (depth[u] > depth[v]) {
                swap(u, v);
            }
            res = (res + seg.rangeSum(pos[u], pos[v])) % MOD;
            cout << res << endl;
        }
    }    return 0;
}
