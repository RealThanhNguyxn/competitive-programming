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
    int N;
    if (!(cin >> N)) {
        return 0;
    }
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int x;
        int y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    vector<int> parent(N + 1, 0);
    vector<int> depth(N + 1, 0);
    vector<int> heavy(N + 1, -1);
    vector<int> sz(N + 1, 0);
    vector<int> order;
    order.reserve(N);
    vector<int> stack;
    stack.push_back(1);
    parent[1] = -1;
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v != parent[u]) {
                parent[v] = u;
                depth[v] = depth[u] + 1;
                stack.push_back(v);
            }
        }
    }
    for (int i = N - 1; i >= 0; --i) {
        int u = order[i];
        sz[u] = 1;
        int maxSub = 0;
        for (int v : adj[u]) {
            if (v != parent[u]) {
                sz[u] += sz[v];
                if (sz[v] > maxSub) {
                    maxSub = sz[v];
                    heavy[u] = v;
                }
            }
        }
    }
    vector<int> head(N + 1, 0);
    vector<int> pos(N + 1, 0);
    int curPos = 0;
    vector<pair<int, int>> stack2;
    stack2.push_back(make_pair(1, 1));
    while (!stack2.empty()) {
        pair<int, int> cur = stack2.back();
        stack2.pop_back();
        int x = cur.first;
        int curHead = cur.second;
        while (x != -1) {
            head[x] = curHead;
            pos[x] = curPos;
            ++curPos;
            for (int v : adj[x]) {
                if (v != parent[x] && v != heavy[x]) {
                    stack2.push_back(make_pair(v, v));
                }
            }
            x = heavy[x];
        }
    }
    struct SegTree {
        int n;
        vector<long long> mx;
        vector<long long> lazy;
        SegTree(int n_) : n(n_) {
            mx.assign(4 * n + 4, 0);
            lazy.assign(4 * n + 4, 0);
        }
        void apply(int node, long long v) {
            mx[node] += v;
            lazy[node] += v;
        }
        void push(int node) {
            if (lazy[node] != 0) {
                apply(node * 2, lazy[node]);
                apply(node * 2 + 1, lazy[node]);
                lazy[node] = 0;
            }
        }
        void update(int node, int l, int r, int ql, int qr, long long v) {
            if (qr < l || r < ql) {
                return;
            }
            if (ql <= l && r <= qr) {
                apply(node, v);
                return;
            }
            push(node);
            int mid = (l + r) / 2;
            update(node * 2, l, mid, ql, qr, v);
            update(node * 2 + 1, mid + 1, r, ql, qr, v);
            mx[node] = max(mx[node * 2], mx[node * 2 + 1]);
        }
        void update(int l, int r, long long v) {
            if (l > r) {
                return;
            }
            update(1, 0, n - 1, l, r, v);
        }
        long long query(int node, int l, int r, int ql, int qr) {
            if (qr < l || r < ql) {
                return -(1LL << 60);
            }
            if (ql <= l && r <= qr) {
                return mx[node];
            }
            push(node);
            int mid = (l + r) / 2;
            long long left = query(node * 2, l, mid, ql, qr);
            long long right = query(node * 2 + 1, mid + 1, r, ql, qr);
            return max(left, right);
        }
        long long query(int l, int r) {
            return query(1, 0, n - 1, l, r);
        }
    };
    SegTree seg(N);
    auto queryPath = [&](int a, int b) {
        long long res = -(1LL << 60);
        while (head[a] != head[b]) {
            if (depth[head[a]] < depth[head[b]]) {
                swap(a, b);
            }
            res = max(res, seg.query(pos[head[a]], pos[a]));
            a = parent[head[a]];
        }
        if (depth[a] > depth[b]) {
            swap(a, b);
        }
        res = max(res, seg.query(pos[a], pos[b]));
        return res;
    };
    int Q;
    cin >> Q;
    for (int i = 0; i < Q; ++i) {
        char type[8];
        cin >> type;
        if (type[0] == 'a') {
            int t;
            long long value;
            cin >> t >> value;
            seg.update(pos[t], pos[t] + sz[t] - 1, value);
        } else {
            int a;
            int b;
            cin >> a >> b;
            cout << queryPath(a, b) << '\n';
        }
    }    return 0;
}
