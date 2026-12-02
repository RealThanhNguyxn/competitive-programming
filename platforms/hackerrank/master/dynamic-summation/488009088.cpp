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
    int n;
    if (!(cin >> n)) {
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
    const int LOG = 18;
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
    struct Op {
        int kind;
        int rangeKind;
        int l;
        int r;
        long long a;
        long long b;
        int m;
        int idx;
    };
    int q;
    cin >> q;
    vector<Op> ops;
    ops.reserve(q);
    int reportCount = 0;
    vector<int> present(102, 0);
    for (int i = 0; i < q; i++) {
        char type;
        cin >> type;
        Op op;
        op.a = 0;
        op.b = 0;
        op.m = 0;
        op.idx = -1;
        op.l = 1;
        op.r = n;
        if (type == 'U') {
            int rr;
            int tt;
            long long aa;
            long long bb;
            cin >> rr >> tt >> aa >> bb;
            rr--;
            tt--;
            op.kind = 0;
            op.a = aa;
            op.b = bb;
            if (tt == rr) {
                op.rangeKind = 0;
            } else if (isAncestor(tt, rr)) {
                int diff = depth[rr] - depth[tt] - 1;
                int node = rr;
                for (int k = 0; k < LOG; k++) {
                    if (diff & (1 << k)) {
                        node = up[k][node];
                    }
                }
                op.rangeKind = 2;
                op.l = tin[node] + 1;
                op.r = tout[node] + 1;
            } else {
                op.rangeKind = 1;
                op.l = tin[tt] + 1;
                op.r = tout[tt] + 1;
            }
        } else {
            int rr;
            int tt;
            int mm;
            cin >> rr >> tt >> mm;
            rr--;
            tt--;
            op.kind = 1;
            op.m = mm;
            op.idx = reportCount;
            reportCount++;
            if (mm >= 1 && mm <= 101) {
                present[mm] = 1;
            }
            if (tt == rr) {
                op.rangeKind = 0;
            } else if (isAncestor(tt, rr)) {
                int diff = depth[rr] - depth[tt] - 1;
                int node = rr;
                for (int k = 0; k < LOG; k++) {
                    if (diff & (1 << k)) {
                        node = up[k][node];
                    }
                }
                op.rangeKind = 2;
                op.l = tin[node] + 1;
                op.r = tout[node] + 1;
            } else {
                op.rangeKind = 1;
                op.l = tin[tt] + 1;
                op.r = tout[tt] + 1;
            }
        }
        ops.push_back(op);
    }
    vector<long long> answers(reportCount, 0);
    vector<int> phi(102, 0);
    for (int i = 1; i <= 101; i++) {
        int result = i;
        int x = i;
        for (int p = 2; p * p <= x; p++) {
            if (x % p == 0) {
                while (x % p == 0) {
                    x /= p;
                }
                result -= result / p;
            }
        }
        if (x > 1) {
            result -= result / x;
        }
        phi[i] = result;
    }
    phi[1] = 1;
    for (int mod = 2; mod <= 101; mod++) {
        if (!present[mod]) {
            continue;
        }
        int ph = phi[mod];
        int maxExp = 2 * ph;
        vector<vector<int>> powTab(mod, vector<int>(maxExp, 0));
        for (int res = 0; res < mod; res++) {
            int cur = 1 % mod;
            for (int e = 0; e < maxExp; e++) {
                powTab[res][e] = cur;
                cur = cur * res % mod;
            }
        }
        vector<int> bit1(n + 2, 0);
        vector<int> bit2(n + 2, 0);
        auto bitAdd = [&](vector<int> &bit, int idx, int val) {
            if (val == 0) {
                return;
            }
            for (int i = idx; i <= n; i += i & (-i)) {
                int nv = bit[i] + val;
                if (nv >= mod) {
                    nv -= mod;
                }
                bit[i] = nv;
            }
        };
        auto bitSum = [&](vector<int> &bit, int idx) {
            int res = 0;
            for (int i = idx; i > 0; i -= i & (-i)) {
                res += bit[i];
                if (res >= mod) {
                    res -= mod;
                }
            }
            return res;
        };
        auto rangeAdd = [&](int l, int r, int v) {
            if (v == 0 || l > r) {
                return;
            }
            bitAdd(bit1, l, v);
            if (r + 1 <= n) {
                bitAdd(bit1, r + 1, (mod - v) % mod);
            }
            int v1 = v * ((l - 1) % mod) % mod;
            bitAdd(bit2, l, v1);
            if (r + 1 <= n) {
                int v2 = v * (r % mod) % mod;
                bitAdd(bit2, r + 1, (mod - v2) % mod);
            }
        };
        auto prefixSum = [&](int x) {
            if (x <= 0) {
                return 0;
            }
            int s1 = bitSum(bit1, x);
            int s2 = bitSum(bit2, x);
            int res = s1 * (x % mod) % mod;
            res -= s2;
            if (res < 0) {
                res += mod;
            }
            return res;
        };
        auto rangeSum = [&](int l, int r) {
            int res = prefixSum(r) - prefixSum(l - 1);
            if (res < 0) {
                res += mod;
            }
            return res;
        };
        int globalAdd = 0;
        for (int i = 0; i < (int)ops.size(); i++) {
            Op &op = ops[i];
            if (op.kind == 0) {
                long long aa = op.a;
                long long bb = op.b;
                int expB = (bb < ph) ? (int)bb : (int)(bb % ph + ph);
                int expA = (aa < ph) ? (int)aa : (int)(aa % ph + ph);
                int term1 = powTab[aa % mod][expB];
                int term2 = powTab[(aa + 1) % mod][expB];
                int term3 = powTab[(bb + 1) % mod][expA];
                int v = term1 + term2 + term3;
                v %= mod;
                if (op.rangeKind == 0) {
                    globalAdd += v;
                    if (globalAdd >= mod) {
                        globalAdd -= mod;
                    }
                } else if (op.rangeKind == 1) {
                    rangeAdd(op.l, op.r, v);
                } else {
                    globalAdd += v;
                    if (globalAdd >= mod) {
                        globalAdd -= mod;
                    }
                    rangeAdd(op.l, op.r, (mod - v) % mod);
                }
            } else if (op.m == mod) {
                int ans = 0;
                if (op.rangeKind == 0) {
                    int base = prefixSum(n);
                    int add = globalAdd * (n % mod) % mod;
                    ans = base + add;
                    if (ans >= mod) {
                        ans -= mod;
                    }
                } else if (op.rangeKind == 1) {
                    int base = rangeSum(op.l, op.r);
                    int len = op.r - op.l + 1;
                    int add = globalAdd * (len % mod) % mod;
                    ans = base + add;
                    if (ans >= mod) {
                        ans -= mod;
                    }
                } else {
                    int totalBase = prefixSum(n);
                    int totalAdd = globalAdd * (n % mod) % mod;
                    int total = totalBase + totalAdd;
                    if (total >= mod) {
                        total -= mod;
                    }
                    int base = rangeSum(op.l, op.r);
                    int len = op.r - op.l + 1;
                    int add = globalAdd * (len % mod) % mod;
                    int interval = base + add;
                    if (interval >= mod) {
                        interval -= mod;
                    }
                    ans = total - interval;
                    if (ans < 0) {
                        ans += mod;
                    }
                }
                answers[op.idx] = ans;
            }
        }
    }
    for (int i = 0; i < reportCount; i++) {
        cout << answers[i] << endl;
    }    return 0;
}
