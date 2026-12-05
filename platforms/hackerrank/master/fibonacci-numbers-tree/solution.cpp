#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const long long MOD = 1000000007LL;
    int N;
    int M;
    if (!(cin >> N >> M)) {
        return 0;
    }
    vector<vector<int>> children(N + 1);
    for (int i = 2; i <= N; i++) {
        int P;
        cin >> P;
        children[P].push_back(i);
    }
    vector<int> parent(N + 1, 0);
    vector<int> depth(N + 1, 0);
    vector<int> heavy(N + 1, -1);
    vector<int> subSize(N + 1, 1);
    vector<int> order;
    order.reserve(N);
    vector<int> stack;
    stack.push_back(1);
    parent[1] = 0;
    depth[1] = 0;
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        order.push_back(u);
        for (int v : children[u]) {
            parent[v] = u;
            depth[v] = depth[u] + 1;
            stack.push_back(v);
        }
    }
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        int maxSub = 0;
        for (int v : children[u]) {
            subSize[u] += subSize[v];
            if (subSize[v] > maxSub) {
                maxSub = subSize[v];
                heavy[u] = v;
            }
        }
    }
    vector<int> head(N + 1, 0);
    vector<int> pos(N + 1, 0);
    vector<int> revPos(N);
    int curPos = 0;
    vector<pair<int, int>> stack2;
    stack2.push_back(make_pair(1, 1));
    while (!stack2.empty()) {
        pair<int, int> cur = stack2.back();
        stack2.pop_back();
        int u = cur.first;
        int h = cur.second;
        while (u != -1) {
            head[u] = h;
            pos[u] = curPos;
            revPos[curPos] = u;
            curPos++;
            for (int v : children[u]) {
                if (v != heavy[u]) {
                    stack2.push_back(make_pair(v, v));
                }
            }
            u = heavy[u];
        }
    }
    vector<long long> fibDepth(N + 3, 0);
    fibDepth[0] = 0;
    fibDepth[1] = 1;
    for (int i = 2; i <= N + 2; i++) {
        fibDepth[i] = (fibDepth[i - 1] + fibDepth[i - 2]) % MOD;
    }
    vector<long long> baseF(N);
    vector<long long> baseF1(N);
    for (int i = 0; i < N; i++) {
        int u = revPos[i];
        baseF[i] = fibDepth[depth[u]];
        baseF1[i] = fibDepth[depth[u] + 1];
    }
    struct SegTree {
        int n;
        long long mod;
        vector<long long> sum;
        vector<long long> sumF;
        vector<long long> sumF1;
        vector<long long> lazyA;
        vector<long long> lazyB;
        SegTree() {
        }
        SegTree(const vector<long long>& baseF, const vector<long long>& baseF1, long long mod_) {
            init(baseF, baseF1, mod_);
        }
        void init(const vector<long long>& baseF, const vector<long long>& baseF1, long long mod_) {
            mod = mod_;
            n = (int)baseF.size();
            sum.assign(4 * n + 4, 0);
            sumF.assign(4 * n + 4, 0);
            sumF1.assign(4 * n + 4, 0);
            lazyA.assign(4 * n + 4, 0);
            lazyB.assign(4 * n + 4, 0);
            build(1, 0, n - 1, baseF, baseF1);
        }
        void build(int node, int l, int r, const vector<long long>& baseF, const vector<long long>& baseF1) {
            if (l == r) {
                sumF[node] = baseF[l];
                sumF1[node] = baseF1[l];
                return;
            }
            int mid = (l + r) / 2;
            build(node * 2, l, mid, baseF, baseF1);
            build(node * 2 + 1, mid + 1, r, baseF, baseF1);
            sumF[node] = (sumF[node * 2] + sumF[node * 2 + 1]) % mod;
            sumF1[node] = (sumF1[node * 2] + sumF1[node * 2 + 1]) % mod;
        }
        void apply(int node, long long A, long long B) {
            sum[node] = (sum[node] + A * sumF[node]) % mod;
            sum[node] = (sum[node] + B * sumF1[node]) % mod;
            lazyA[node] += A;
            if (lazyA[node] >= mod) {
                lazyA[node] -= mod;
            }
            lazyB[node] += B;
            if (lazyB[node] >= mod) {
                lazyB[node] -= mod;
            }
        }
        void push(int node) {
            if (lazyA[node] != 0 || lazyB[node] != 0) {
                apply(node * 2, lazyA[node], lazyB[node]);
                apply(node * 2 + 1, lazyA[node], lazyB[node]);
                lazyA[node] = 0;
                lazyB[node] = 0;
            }
        }
        void update(int node, int l, int r, int ql, int qr, long long A, long long B) {
            if (qr < l || r < ql) {
                return;
            }
            if (ql <= l && r <= qr) {
                apply(node, A, B);
                return;
            }
            push(node);
            int mid = (l + r) / 2;
            update(node * 2, l, mid, ql, qr, A, B);
            update(node * 2 + 1, mid + 1, r, ql, qr, A, B);
            sum[node] = (sum[node * 2] + sum[node * 2 + 1]) % mod;
        }
        void update(int l, int r, long long A, long long B) {
            if (l > r) {
                return;
            }
            update(1, 0, n - 1, l, r, A, B);
        }
        long long query(int node, int l, int r, int ql, int qr) {
            if (qr < l || r < ql) {
                return 0;
            }
            if (ql <= l && r <= qr) {
                return sum[node];
            }
            push(node);
            int mid = (l + r) / 2;
            long long left = query(node * 2, l, mid, ql, qr);
            long long right = query(node * 2 + 1, mid + 1, r, ql, qr);
            return (left + right) % mod;
        }
        long long query(int l, int r) {
            if (l > r) {
                return 0;
            }
            return query(1, 0, n - 1, l, r);
        }
    };
    SegTree seg(baseF, baseF1, MOD);
    struct FibCalc {
        long long mod;
        long long fibPos(long long n) {
            long long a = 0;
            long long b = 1;
            for (int i = 60; i >= 0; i--) {
                long long t = (2 * b % mod - a + mod) % mod;
                long long c = a * t % mod;
                long long d = (a * a % mod + b * b % mod) % mod;
                if (((n >> i) & 1LL) == 0) {
                    a = c;
                    b = d;
                } else {
                    a = d;
                    b = (c + d) % mod;
                }
            }
            return a;
        }
        long long fibAny(long long n) {
            if (n >= 0) {
                return fibPos(n);
            }
            long long t = -n;
            long long f = fibPos(t);
            if (t % 2 == 0) {
                f = (mod - f) % mod;
            }
            return f;
        }
    };
    FibCalc calc;
    calc.mod = MOD;
    string out;
    for (int i = 0; i < M; i++) {
        char op;
        cin >> op;
        if (op == 'U' || op == 'u') {
            int X;
            long long k;
            cin >> X >> k;
            long long B = calc.fibAny(k - depth[X]);
            long long A = calc.fibAny(k - 1 - depth[X]);
            int l = pos[X];
            int r = pos[X] + subSize[X] - 1;
            seg.update(l, r, A, B);
        } else if (op == 'Q' || op == 'q') {
            int X;
            int Y;
            cin >> X >> Y;
            long long ans = 0;
            int x = X;
            int y = Y;
            while (head[x] != head[y]) {
                if (depth[head[x]] < depth[head[y]]) {
                    int tmp = x;
                    x = y;
                    y = tmp;
                }
                ans += seg.query(pos[head[x]], pos[x]);
                ans %= MOD;
                x = parent[head[x]];
            }
            if (depth[x] > depth[y]) {
                int tmp = x;
                x = y;
                y = tmp;
            }
            ans += seg.query(pos[x], pos[y]);
            ans %= MOD;
            out.append(to_string(ans));
            out.push_back(char(10));
        }
    }
    cout << out;    return 0;
}
