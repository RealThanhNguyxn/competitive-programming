#include <bits/stdc++.h>
using namespace std;

struct TwoSAT {
    int n;
    vector<vector<int>> g, rg;
    bool ok;

    TwoSAT(int n = 0) { init(n); }

    void init(int n_) {
        n = n_;
        g.assign(2 * n, {});
        rg.assign(2 * n, {});
        ok = true;
    }

    // code format:
    // 0 = const false
    // 1 = const true
    // (v<<1)|neg for variable x_v (1-based), value = x_v xor neg
    static int code_var(int v, int neg = 0) { return (v << 1) | neg; }

    int node_of(int code) const {
        int v = code >> 1;      // 1..n
        int neg = code & 1;     // 0 => x_v, 1 => !x_v
        return 2 * (v - 1) + neg;
    }

    void add_imp_node(int a, int b) {
        g[a].push_back(b);
        rg[b].push_back(a);
    }

    void add_true(int a) {
        if (!ok) return;
        int v = a >> 1;
        if (v == 0) {
            if ((a & 1) == 0) ok = false;
            return;
        }
        int na = node_of(a ^ 1);
        int pa = node_of(a);
        add_imp_node(na, pa);
    }

    void add_or(int a, int b) {
        if (!ok) return;
        int va = a >> 1, vb = b >> 1;

        if (va == 0 && vb == 0) {
            if (((a & 1) | (b & 1)) == 0) ok = false;
            return;
        }
        if (va == 0) {
            if (a & 1) return;
            add_true(b);
            return;
        }
        if (vb == 0) {
            if (b & 1) return;
            add_true(a);
            return;
        }

        int na = node_of(a ^ 1);
        int nb = node_of(b ^ 1);
        int pa = node_of(a);
        int pb = node_of(b);

        add_imp_node(na, pb);
        add_imp_node(nb, pa);
    }

    void add_eq_const(int a, int val) {
        // value(a) == val
        add_true(a ^ (val ^ 1));
    }

    void add_xor(int a, int b, int val) {
        // value(a) xor value(b) == val
        if (val == 0) {
            add_or(a, b ^ 1);
            add_or(a ^ 1, b);
        } else {
            add_or(a, b);
            add_or(a ^ 1, b ^ 1);
        }
    }

    bool solve(vector<int>& ans) {
        if (!ok) return false;

        int N = 2 * n;
        vector<int> used(N, 0), order;
        order.reserve(N);

        function<void(int)> dfs1 = [&](int v) {
            used[v] = 1;
            for (int to : g[v]) {
                if (!used[to]) dfs1(to);
            }
            order.push_back(v);
        };

        for (int i = 0; i < N; ++i) {
            if (!used[i]) dfs1(i);
        }

        vector<int> comp(N, -1);
        function<void(int, int)> dfs2 = [&](int v, int c) {
            comp[v] = c;
            for (int to : rg[v]) {
                if (comp[to] == -1) dfs2(to, c);
            }
        };

        int cc = 0;
        for (int i = N - 1; i >= 0; --i) {
            int v = order[i];
            if (comp[v] == -1) dfs2(v, cc++);
        }

        ans.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            int t = 2 * (i - 1);     // x_i
            int f = t + 1;           // !x_i
            if (comp[t] == comp[f]) return false;
            ans[i] = (comp[t] > comp[f]);
        }
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int r, c;
        cin >> r >> c;

        vector<vector<int>> P(r + 1, vector<int>(c + 1));
        for (int i = 1; i <= r; ++i) {
            string s;
            cin >> s;
            for (int j = 1; j <= c; ++j) {
                P[i][j] = (s[j - 1] == 'B');
            }
        }

        // L[i][j] = A[i][j] xor A[i-1][j-1], j in [1..c+1]
        // R[i][j] = A[i][j] xor A[i-1][j+1], j in [0..c]
        auto lid = [c](int i, int j) { return i * (c + 2) + j; };
        auto rid = [c](int i, int j) { return i * (c + 1) + j; };

        vector<int> L((r + 2) * (c + 2), 0);
        vector<int> R((r + 2) * (c + 1), 0);

        R[rid(1, 0)] = 0; // const false
        for (int j = 1; j <= c; ++j) {
            L[lid(1, j)] = TwoSAT::code_var(j, 0);
            R[rid(1, j)] = TwoSAT::code_var(j, 0);
        }
        L[lid(1, c + 1)] = 0; // const false

        for (int i = 2; i <= r + 1; ++i) {
            R[rid(i, 0)] = L[lid(i - 1, 1)];
            for (int j = 1; j <= c; ++j) {
                L[lid(i, j)] = L[lid(i - 1, j + 1)] ^ P[i - 1][j];
                R[rid(i, j)] = R[rid(i - 1, j - 1)] ^ P[i - 1][j];
            }
            L[lid(i, c + 1)] = R[rid(i - 1, c)];
        }

        TwoSAT sat(c);

        // Every 2x2 square: at least one diagonal xor must be 1
        for (int i = 1; i <= r - 1; ++i) {
            for (int j = 1; j <= c - 1; ++j) {
                sat.add_or(L[lid(i + 1, j + 1)], R[rid(i + 1, j)]);
            }
        }

        // Bottom row frog constraints
        sat.add_eq_const(L[lid(r, 2)], P[r][1]);
        sat.add_eq_const(R[rid(r, c - 1)], P[r][c]);
        for (int j = 2; j <= c - 1; ++j) {
            sat.add_xor(R[rid(r + 1, j - 2)], L[lid(r, j + 1)], P[r][j]);
        }

        vector<int> top;
        if (!sat.solve(top)) {
            cout << "NO\n";
            continue;
        }

        // Reconstruct cell values A[1..r][1..c], outside cells are 0
        vector<vector<int>> A(r + 2, vector<int>(c + 2, 0));
        for (int j = 1; j <= c; ++j) {
            A[1][j] = top[j];
        }

        for (int i = 1; i <= r - 1; ++i) {
            for (int j = 1; j <= c; ++j) {
                A[i + 1][j] = P[i][j] ^ A[i - 1][j] ^ A[i][j - 1] ^ A[i][j + 1];
            }
        }

        cout << "YES\n";

        // Horizontal segments: between rows i and i+1, i = 0..r
        for (int i = 0; i <= r; ++i) {
            for (int j = 1; j <= c; ++j) {
                cout << (A[i][j] ^ A[i + 1][j]);
            }
            cout << '\n';
        }

        // Vertical segments: between cols j and j+1, j = 0..c
        for (int i = 1; i <= r; ++i) {
            for (int j = 0; j <= c; ++j) {
                cout << (A[i][j] ^ A[i][j + 1]);
            }
            cout << '\n';
        }
    }

    return 0;
}