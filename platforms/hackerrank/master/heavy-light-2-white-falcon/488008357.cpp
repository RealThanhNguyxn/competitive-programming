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
        int u;
        int v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(n, -1);
    vector<int> depth(n, 0);
    vector<int> heavy(n, -1);
    vector<int> subSize(n, 1);
    vector<int> order;
    order.reserve(n);
    vector<int> stack;
    if (n > 0) {
        stack.push_back(0);
        parent[0] = 0;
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
            stack.push_back(nb);
        }
    }
    for (int i = n - 1; i >= 0; i--) {
        int node = order[i];
        int maxSub = 0;
        for (int j = 0; j < (int)adj[node].size(); j++) {
            int nb = adj[node][j];
            if (nb == parent[node]) {
                continue;
            }
            subSize[node] += subSize[nb];
            if (subSize[nb] > maxSub) {
                maxSub = subSize[nb];
                heavy[node] = nb;
            }
        }
    }
    vector<int> head(n, 0);
    vector<int> pos(n, 0);
    int curPos = 0;
    vector<pair<int, int>> stack2;
    if (n > 0) {
        stack2.push_back(make_pair(0, 0));
    }
    while (!stack2.empty()) {
        pair<int, int> cur = stack2.back();
        stack2.pop_back();
        int node = cur.first;
        int h = cur.second;
        int u = node;
        while (u != -1) {
            head[u] = h;
            pos[u] = curPos;
            curPos++;
            for (int i = (int)adj[u].size() - 1; i >= 0; i--) {
                int nb = adj[u][i];
                if (nb == parent[u] || nb == heavy[u]) {
                    continue;
                }
                stack2.push_back(make_pair(nb, nb));
            }
            u = heavy[u];
        }
    }
    int Bsize = 320;
    int nb = (n + Bsize - 1) / Bsize;
    if (nb == 0) {
        nb = 1;
    }
    vector<long long> arr(n, 0);
    vector<long long> lazyA(nb, 0);
    vector<long long> lazyB(nb, 0);
    vector<long long> blockSum(nb, 0);
    auto rangeAdd = [&](int l, int r, long long A, long long B) {
        A = (A % MOD + MOD) % MOD;
        B = (B % MOD + MOD) % MOD;
        int bl = l / Bsize;
        int br = r / Bsize;
        for (int b = bl; b <= br; b++) {
            int blockL = b * Bsize;
            int blockR = min(blockL + Bsize - 1, n - 1);
            if (l <= blockL && blockR <= r) {
                lazyA[b] = (lazyA[b] + A) % MOD;
                lazyB[b] = (lazyB[b] + B) % MOD;
                long long len = blockR - blockL + 1;
                long long sumPos = (long long)(blockL + blockR) * len / 2;
                blockSum[b] = (blockSum[b] + A * len + B * sumPos) % MOD;
            } else {
                int start = max(l, blockL);
                int end = min(r, blockR);
                for (int p = start; p <= end; p++) {
                    long long add = (A + B * p) % MOD;
                    arr[p] = (arr[p] + add) % MOD;
                    blockSum[b] = (blockSum[b] + add) % MOD;
                }
            }
        }
    };
    auto rangeSum = [&](int l, int r) {
        long long res = 0;
        int bl = l / Bsize;
        int br = r / Bsize;
        for (int b = bl; b <= br; b++) {
            int blockL = b * Bsize;
            int blockR = min(blockL + Bsize - 1, n - 1);
            if (l <= blockL && blockR <= r) {
                res = (res + blockSum[b]) % MOD;
            } else {
                int start = max(l, blockL);
                int end = min(r, blockR);
                for (int p = start; p <= end; p++) {
                    long long val = (arr[p] + lazyA[b] + lazyB[b] * p) % MOD;
                    res = (res + val) % MOD;
                }
            }
        }
        return res;
    };
    struct SegInfo {
        int l;
        int r;
        int dir;
    };
    for (int i = 0; i < q; i++) {
        int type;
        cin >> type;
        if (type == 1) {
            int u;
            int v;
            long long x;
            cin >> u >> v >> x;
            x = x % MOD;
            vector<SegInfo> left;
            vector<SegInfo> down;
            int U = u;
            int V = v;
            while (head[U] != head[V]) {
                if (depth[head[U]] >= depth[head[V]]) {
                    SegInfo s;
                    s.l = pos[head[U]];
                    s.r = pos[U];
                    s.dir = -1;
                    left.push_back(s);
                    U = parent[head[U]];
                } else {
                    SegInfo s;
                    s.l = pos[head[V]];
                    s.r = pos[V];
                    s.dir = 1;
                    down.push_back(s);
                    V = parent[head[V]];
                }
            }
            if (depth[U] <= depth[V]) {
                SegInfo s;
                s.l = pos[U];
                s.r = pos[V];
                s.dir = 1;
                left.push_back(s);
            } else {
                SegInfo s;
                s.l = pos[V];
                s.r = pos[U];
                s.dir = -1;
                left.push_back(s);
            }
            for (int j = (int)down.size() - 1; j >= 0; j--) {
                left.push_back(down[j]);
            }
            long long coeff = 1;
            for (int j = 0; j < (int)left.size(); j++) {
                int l = left[j].l;
                int r = left[j].r;
                long long len = r - l + 1;
                if (left[j].dir == 1) {
                    long long A = x * ((coeff - l) % MOD) % MOD;
                    long long B = x;
                    rangeAdd(l, r, A, B);
                } else {
                    long long A = x * ((coeff + r) % MOD) % MOD;
                    long long B = MOD - x;
                    rangeAdd(l, r, A, B);
                }
                coeff += len;
            }
        } else {
            int u;
            int v;
            cin >> u >> v;
            long long res = 0;
            while (head[u] != head[v]) {
                if (depth[head[u]] < depth[head[v]]) {
                    swap(u, v);
                }
                res = (res + rangeSum(pos[head[u]], pos[u])) % MOD;
                u = parent[head[u]];
            }
            if (depth[u] > depth[v]) {
                swap(u, v);
            }
            res = (res + rangeSum(pos[u], pos[v])) % MOD;
            cout << res % MOD << "\n";
        }
    }    return 0;
}
