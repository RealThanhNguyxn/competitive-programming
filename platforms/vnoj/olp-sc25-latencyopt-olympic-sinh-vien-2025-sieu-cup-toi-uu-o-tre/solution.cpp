#include <bits/stdc++.h>
using namespace std;

struct Info {
    long long d1 = 0, d2 = 0, dm = 0;
};

Info merge_info(const Info& a, const Info& b) {
    if (a.d1 >= b.d1) return {a.d1, max(a.d2, b.d1), max(a.dm, b.dm)};
    return {b.d1, max(b.d2, a.d1), max(a.dm, b.dm)};
}

template <size_t K>
void push_top(array<pair<long long, int>, K>& a, long long v, int id) {
    for (size_t i = 0; i < K; ++i) {
        if (v > a[i].first) {
            for (size_t j = K - 1; j > i; --j) a[j] = a[j - 1];
            a[i] = {v, id};
            return;
        }
    }
}

struct Solver {
    int n, LOG;
    vector<int> dep;
    vector<long long> up, up_dm;
    vector<array<pair<long long, int>, 4>> top_d;
    vector<array<pair<long long, int>, 3>> top_dm;
    vector<vector<int>> anc;
    vector<vector<Info>> jump;

    Solver(int n_, const vector<vector<pair<int, int>>>& adj) : n(n_) {
        LOG = __lg(max(1, n)) + 1;
        dep.assign(n + 1, 0);
        up.assign(n + 1, 0);
        up_dm.assign(n + 1, 0);
        top_d.assign(n + 1, {{{0, -1}, {0, -1}, {0, -1}, {0, -1}}});
        top_dm.assign(n + 1, {{{0, -1}, {0, -1}, {0, -1}}});
        anc.assign(LOG, vector<int>(n + 1, 1));
        jump.assign(LOG, vector<Info>(n + 1));

        vector<int> par(n + 1, 0), pw(n + 1, 0), ord;
        ord.reserve(n);
        ord.push_back(1);
        for (int i = 0; i < n; ++i) {
            int u = ord[i];
            for (auto [v, w] : adj[u]) {
                if (v == par[u]) continue;
                par[v] = u;
                pw[v] = w;
                dep[v] = dep[u] + 1;
                anc[0][v] = u;
                ord.push_back(v);
            }
        }

        vector<long long> down(n + 1, 0), sub_dm(n + 1, 0);
        for (int i = n - 1; i >= 0; --i) {
            int u = ord[i];
            for (auto [v, w] : adj[u]) {
                if (v == par[u]) continue;
                push_top(top_d[u], w + down[v], v);
                push_top(top_dm[u], sub_dm[v], v);
            }
            down[u] = top_d[u][0].first;
            sub_dm[u] = max(top_dm[u][0].first, top_d[u][0].first + top_d[u][1].first);
        }

        for (int i = 1; i < n; ++i) {
            int c = ord[i], u = par[c];
            long long sd1 = 0, sd2 = 0, sdm = 0;
            for (auto [val, id] : top_d[u]) {
                if (id == c) continue;
                if (!sd1) sd1 = val;
                else { sd2 = val; break; }
            }
            for (auto [val, id] : top_dm[u]) {
                if (id == c) continue;
                sdm = val;
                break;
            }
            jump[0][c] = {sd1, sd2, sdm};
            up[c] = pw[c] + max(up[u], sd1);
            up_dm[c] = max({up_dm[u], sdm, sd1 + max(sd2, up[u])});
        }

        for (int k = 1; k < LOG; ++k) {
            for (int u = 1; u <= n; ++u) {
                int mid = anc[k - 1][u];
                anc[k][u] = anc[k - 1][mid];
                jump[k][u] = merge_info(jump[k - 1][u], jump[k - 1][mid]);
            }
        }
    }

    long long query(int a, int b) const {
        if (dep[a] < dep[b]) swap(a, b);
        Info res = {top_d[a][0].first, top_d[a][1].first, top_dm[a][0].first};

        int diff = dep[a] - dep[b];
        for (int k = 0; k < LOG; ++k) {
            if ((diff >> k) & 1) {
                res = merge_info(res, jump[k][a]);
                a = anc[k][a];
            }
        }

        if (a == b) {
            res = merge_info(res, {up[b], 0, up_dm[b]});
            return max(res.dm, res.d1 + res.d2);
        }

        res = merge_info(res, {top_d[b][0].first, top_d[b][1].first, top_dm[b][0].first});
        for (int k = LOG - 1; k >= 0; --k) {
            if (anc[k][a] != anc[k][b]) {
                res = merge_info(res, jump[k][a]);
                res = merge_info(res, jump[k][b]);
                a = anc[k][a];
                b = anc[k][b];
            }
        }

        int l = anc[0][a];
        long long ld1 = 0, ld2 = 0, ldm = 0;
        for (auto [val, id] : top_d[l]) {
            if (id == a || id == b) continue;
            if (!ld1) ld1 = val;
            else { ld2 = val; break; }
        }
        for (auto [val, id] : top_dm[l]) {
            if (id == a || id == b) continue;
            ldm = val;
            break;
        }
        res = merge_info(res, {ld1, ld2, ldm});
        res = merge_info(res, {up[l], 0, up_dm[l]});
        return max(res.dm, res.d1 + res.d2);
    }
};

void solve() {
    int n;
    cin >> n;
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    Solver s(n, adj);
    int q;
    cin >> q;
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << s.query(a, b) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

#ifdef LOCAL
    {
        vector<vector<pair<int, int>>> g(8);
        auto add = [&](int u, int v, int w) { g[u].push_back({v, w}); g[v].push_back({u, w}); };
        add(1,2,4); add(2,3,7); add(2,4,2); add(4,5,6); add(4,6,3); add(6,7,5);
        Solver s(7, g);
        assert(s.query(5, 3) == 12);
        assert(s.query(1, 7) == 13);
        assert(s.query(3, 6) == 11);
    }
#endif

    int T;
    if (!(cin >> T)) return 0;
    while (T--) solve();
}
