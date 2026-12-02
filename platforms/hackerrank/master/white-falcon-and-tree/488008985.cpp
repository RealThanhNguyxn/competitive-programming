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
    if (!(cin >> n)) {
        return 0;
    }
    vector<long long> initA(n);
    vector<long long> initB(n);
    for (int i = 0; i < n; i++) {
        cin >> initA[i] >> initB[i];
        initA[i] %= MOD;
        initB[i] %= MOD;
    }
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int u;
        int v;
        cin >> u >> v;
        u--;
        v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(n, 0);
    vector<int> depth(n, 0);
    vector<int> heavy(n, -1);
    vector<int> sz(n, 1);
    vector<int> order;
    order.reserve(n);
    vector<int> stack1;
    stack1.push_back(0);
    parent[0] = 0;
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
    stackNode.push_back(0);
    stackHead.push_back(0);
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
    vector<long long> baseA(n);
    vector<long long> baseB(n);
    for (int i = 0; i < n; i++) {
        baseA[pos[i]] = initA[i];
        baseB[pos[i]] = initB[i];
    }
    struct Func {
        long long A;
        long long B;
    };
    int blockSize = 320;
    int nb = (n + blockSize - 1) / blockSize;
    vector<long long> blkFA(nb, 1);
    vector<long long> blkFB(nb, 0);
    vector<long long> blkRA(nb, 1);
    vector<long long> blkRB(nb, 0);
    vector<long long> blkLzA(nb, 0);
    vector<long long> blkLzB(nb, 0);
    vector<int> blkLz(nb, 0);
    auto recompute = [&](int b) {
        int L = b * blockSize;
        int R = min(n, L + blockSize) - 1;
        long long fA = 1;
        long long fB = 0;
        for (int i = L; i <= R; i++) {
            long long nA = baseA[i] * fA % MOD;
            long long nB = (baseA[i] * fB + baseB[i]) % MOD;
            fA = nA;
            fB = nB;
        }
        blkFA[b] = fA;
        blkFB[b] = fB;
        long long rA = 1;
        long long rB = 0;
        for (int i = R; i >= L; i--) {
            long long nA = baseA[i] * rA % MOD;
            long long nB = (baseA[i] * rB + baseB[i]) % MOD;
            rA = nA;
            rB = nB;
        }
        blkRA[b] = rA;
        blkRB[b] = rB;
    };
    for (int b = 0; b < nb; b++) {
        recompute(b);
    }
    auto pushBlock = [&](int b) {
        if (blkLz[b]) {
            int L = b * blockSize;
            int R = min(n, L + blockSize) - 1;
            for (int i = L; i <= R; i++) {
                baseA[i] = blkLzA[b];
                baseB[i] = blkLzB[b];
            }
            blkLz[b] = 0;
        }
    };
    auto powGeom = [&](long long a, int len, long long &outPow, long long &outSum) {
        long long resPow = 1;
        long long resSum = 0;
        long long basePow = a;
        long long baseSum = 1;
        int e = len;
        while (e > 0) {
            if (e & 1) {
                resSum = (resSum + resPow * baseSum) % MOD;
                resPow = resPow * basePow % MOD;
            }
            baseSum = (baseSum + basePow * baseSum) % MOD;
            basePow = basePow * basePow % MOD;
            e >>= 1;
        }
        outPow = resPow;
        outSum = resSum;
    };
    auto rangeAssign = [&](int l, int r, long long a, long long b) {
        int bl = l / blockSize;
        int br = r / blockSize;
        if (bl == br) {
            pushBlock(bl);
            for (int i = l; i <= r; i++) {
                baseA[i] = a;
                baseB[i] = b;
            }
            recompute(bl);
            return;
        }
        pushBlock(bl);
        int endL = (bl + 1) * blockSize - 1;
        for (int i = l; i <= endL; i++) {
            baseA[i] = a;
            baseB[i] = b;
        }
        recompute(bl);
        pushBlock(br);
        int startR = br * blockSize;
        for (int i = startR; i <= r; i++) {
            baseA[i] = a;
            baseB[i] = b;
        }
        recompute(br);
        for (int blk = bl + 1; blk <= br - 1; blk++) {
            int L = blk * blockSize;
            int R = min(n, L + blockSize) - 1;
            int len = R - L + 1;
            long long p;
            long long s;
            powGeom(a, len, p, s);
            blkFA[blk] = p;
            blkFB[blk] = b * s % MOD;
            blkRA[blk] = p;
            blkRB[blk] = b * s % MOD;
            blkLzA[blk] = a;
            blkLzB[blk] = b;
            blkLz[blk] = 1;
        }
    };
    auto composeAfter = [&](Func first, Func second) {
        Func res;
        res.A = second.A * first.A % MOD;
        res.B = (second.A * first.B + second.B) % MOD;
        return res;
    };
    auto rangeQueryForward = [&](int l, int r) {
        Func res;
        res.A = 1;
        res.B = 0;
        int bl = l / blockSize;
        int br = r / blockSize;
        if (bl == br) {
            pushBlock(bl);
            for (int i = l; i <= r; i++) {
                Func leaf;
                leaf.A = baseA[i];
                leaf.B = baseB[i];
                res = composeAfter(res, leaf);
            }
            return res;
        }
        pushBlock(bl);
        int endL = (bl + 1) * blockSize - 1;
        for (int i = l; i <= endL; i++) {
            Func leaf;
            leaf.A = baseA[i];
            leaf.B = baseB[i];
            res = composeAfter(res, leaf);
        }
        for (int blk = bl + 1; blk <= br - 1; blk++) {
            Func bf;
            bf.A = blkFA[blk];
            bf.B = blkFB[blk];
            res = composeAfter(res, bf);
        }
        pushBlock(br);
        int startR = br * blockSize;
        for (int i = startR; i <= r; i++) {
            Func leaf;
            leaf.A = baseA[i];
            leaf.B = baseB[i];
            res = composeAfter(res, leaf);
        }
        return res;
    };
    auto rangeQueryReverse = [&](int l, int r) {
        Func res;
        res.A = 1;
        res.B = 0;
        int bl = l / blockSize;
        int br = r / blockSize;
        if (bl == br) {
            pushBlock(bl);
            for (int i = r; i >= l; i--) {
                Func leaf;
                leaf.A = baseA[i];
                leaf.B = baseB[i];
                res = composeAfter(res, leaf);
            }
            return res;
        }
        pushBlock(br);
        int startR = br * blockSize;
        for (int i = r; i >= startR; i--) {
            Func leaf;
            leaf.A = baseA[i];
            leaf.B = baseB[i];
            res = composeAfter(res, leaf);
        }
        for (int blk = br - 1; blk >= bl + 1; blk--) {
            Func bf;
            bf.A = blkRA[blk];
            bf.B = blkRB[blk];
            res = composeAfter(res, bf);
        }
        pushBlock(bl);
        int endL = (bl + 1) * blockSize - 1;
        for (int i = endL; i >= l; i--) {
            Func leaf;
            leaf.A = baseA[i];
            leaf.B = baseB[i];
            res = composeAfter(res, leaf);
        }
        return res;
    };
    int q;
    cin >> q;
    for (int i = 0; i < q; i++) {
        int type;
        cin >> type;
        if (type == 1) {
            int u;
            int v;
            long long a;
            long long b;
            cin >> u >> v >> a >> b;
            u--;
            v--;
            a %= MOD;
            b %= MOD;
            while (head[u] != head[v]) {
                if (depth[head[u]] < depth[head[v]]) {
                    swap(u, v);
                }
                rangeAssign(pos[head[u]], pos[u], a, b);
                u = parent[head[u]];
            }
            if (depth[u] > depth[v]) {
                swap(u, v);
            }
            rangeAssign(pos[u], pos[v], a, b);
        } else {
            int u;
            int v;
            long long x;
            cin >> u >> v >> x;
            u--;
            v--;
            x %= MOD;
            Func leftRes;
            leftRes.A = 1;
            leftRes.B = 0;
            vector<Func> rightParts;
            int uu = u;
            int vv = v;
            while (head[uu] != head[vv]) {
                if (depth[head[uu]] > depth[head[vv]]) {
                    Func seg = rangeQueryReverse(pos[head[uu]], pos[uu]);
                    leftRes = composeAfter(leftRes, seg);
                    uu = parent[head[uu]];
                } else {
                    Func seg = rangeQueryForward(pos[head[vv]], pos[vv]);
                    rightParts.push_back(seg);
                    vv = parent[head[vv]];
                }
            }
            if (depth[uu] > depth[vv]) {
                Func seg = rangeQueryReverse(pos[vv], pos[uu]);
                leftRes = composeAfter(leftRes, seg);
            } else {
                Func seg = rangeQueryForward(pos[uu], pos[vv]);
                rightParts.push_back(seg);
            }
            for (int j = (int)rightParts.size() - 1; j >= 0; j--) {
                leftRes = composeAfter(leftRes, rightParts[j]);
            }
            long long ans = (leftRes.A * x + leftRes.B) % MOD;
            cout << ans << endl;
        }
    }    return 0;
}
