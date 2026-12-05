#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Quad {
    ll a, b, c; // ax^2 + bx + c
};

// return true iff f(x) < g(x) for all real x
static inline bool always_less(const Quad& f, const Quad& g) {
    if (f.a > g.a) return false;                 // g-f opens downward -> can't be >0 for all x
    if (f.a == g.a) {
        // g-f is linear/constant. For >0 for all x, must be constant positive.
        return (f.b == g.b) && (f.c < g.c);      // g-f = (g.c - f.c) > 0
    }
    // g-f is quadratic with positive leading coefficient
    ll A = g.a - f.a;
    ll B = g.b - f.b;
    ll C = g.c - f.c;
    // Need discriminant < 0 so it never touches 0; with A>0 => always positive
    return B * B - 4LL * A * C < 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<Quad> vec(n);
        for (auto &q : vec) cin >> q.a >> q.b >> q.c;

        vector<vector<int>> adj(n), radj(n);
        vector<int> indeg(n, 0), rIndeg(n, 0);
        vector<int> dpF(n, 1), dpR(n, 1);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) if (i != j) {
                if (always_less(vec[i], vec[j])) {
                    adj[i].push_back(j);
                    indeg[j]++;

                    radj[j].push_back(i);
                    rIndeg[i]++;
                }
            }
        }

        // topo + longest path on adj (increasing)
        queue<int> q;
        for (int i = 0; i < n; i++) if (indeg[i] == 0) q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                dpF[v] = max(dpF[v], dpF[u] + 1);
                if (--indeg[v] == 0) q.push(v);
            }
        }

        // topo + longest path on reversed graph (decreasing)
        for (int i = 0; i < n; i++) if (rIndeg[i] == 0) q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : radj[u]) {
                dpR[v] = max(dpR[v], dpR[u] + 1);
                if (--rIndeg[v] == 0) q.push(v);
            }
        }

        for (int i = 0; i < n; i++) {
            cout << (dpF[i] + dpR[i] - 1) << " \n"[i + 1 == n];
        }
    }
    return 0;
}
