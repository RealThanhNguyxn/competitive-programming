#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Solver {
    int n, q;
    vector<vector<int>> child;
    vector<ll> dist;
    vector<ll> query;
    vector<int> ans;

    ll mx;
    ll cap;

    ll lcm_cap(ll a, ll b) {
        ll g = std::gcd(a, b);
        __int128 v = (__int128)(a / g) * b;
        if (v > mx) return cap;
        return (ll)v;
    }

    int walk_exact(int u, ll m) {
        while (!child[u].empty()) {
            int d = (int)child[u].size();
            int r = (int)((m + dist[u]) % d);
            u = child[u][r];
        }
        return u;
    }

    void dfs(int u, vector<int> ids, ll R, ll M) {
        while (true) {
            if (child[u].empty()) {
                for (int id : ids) ans[id] = u;
                return;
            }

            if (M > mx) {
                int leaf = walk_exact(u, query[ids[0]]);
                for (int id : ids) ans[id] = leaf;
                return;
            }

            int d = (int)child[u].size();

            if (M % d == 0) {
                int r = (int)((R + dist[u]) % d);
                u = child[u][r];
            } else {
                break;
            }
        }

        int d = (int)child[u].size();
        ll nM = lcm_cap(M, (ll)d);

        vector<vector<int>> bucket(d);

        for (int id : ids) {
            int r = (int)((query[id] + dist[u]) % d);
            bucket[r].push_back(id);
        }

        for (int r = 0; r < d; r++) {
            if (bucket[r].empty()) continue;

            ll nR = 0;
            if (nM <= mx) {
                nR = query[bucket[r][0]] % nM;
            }

            dfs(child[u][r], std::move(bucket[r]), nR, nM);
        }
    }

    void solve_one() {
        cin >> n >> q;

        child.assign(n + 1, {});
        dist.assign(n + 1, 0);

        vector<int> parent(n + 1);

        for (int i = 2; i <= n; i++) {
            cin >> parent[i];
            child[parent[i]].push_back(i);
        }

        for (int i = 2; i <= n; i++) {
            ll l;
            cin >> l;
            dist[i] = dist[parent[i]] + l;
        }

        query.resize(q);
        mx = 0;

        for (int i = 0; i < q; i++) {
            cin >> query[i];
            mx = max(mx, query[i]);
        }

        cap = mx + 1;
        ans.assign(q, 1);

        vector<int> ids(q);
        iota(ids.begin(), ids.end(), 0);

        dfs(1, std::move(ids), 0, 1);

        for (int i = 0; i < q; i++) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        Solver solver;
        solver.solve_one();
    }

    return 0;
}