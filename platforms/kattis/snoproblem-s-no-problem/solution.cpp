#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

using namespace std;

struct Edge {
    int to;
    long long w;
};

struct Entry {
    long long val = 0;
    int node = -1;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<Edge>> adj(n + 1);
    long long total_w = 0;
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        long long d;
        cin >> u >> v >> d;
        adj[u].push_back({v, d});
        adj[v].push_back({u, d});
        total_w += d;
    }

    if (n == 1) {
        cout << 0 << "\n";
        return 0;
    }

    // BFS ordering for iterative bottom-up / top-down passes
    vector<int> parent(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);
    for (int i = 0; i < n; ++i) {
        int u = order[i];
        for (const auto& e : adj[u]) {
            if (e.to != parent[u]) {
                parent[e.to] = u;
                order.push_back(e.to);
            }
        }
    }

    vector<long long> down1(n + 1, 0), sub_diam(n + 1, 0);
    vector<array<Entry, 3>> top_down(n + 1);
    vector<array<Entry, 2>> top_diam(n + 1);

    // Pass 1: Bottom-up
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        for (const auto& e : adj[u]) {
            int v = e.to;
            if (v == parent[u]) continue;

            long long branch = e.w + down1[v];
            Entry cand{branch, v};
            for (int k = 0; k < 3; ++k) {
                if (cand.val > top_down[u][k].val) {
                    swap(cand, top_down[u][k]);
                }
            }

            Entry dcand{sub_diam[v], v};
            for (int k = 0; k < 2; ++k) {
                if (dcand.val > top_diam[u][k].val) {
                    swap(dcand, top_diam[u][k]);
                }
            }
        }
        down1[u] = top_down[u][0].val;
        sub_diam[u] = max(top_down[u][0].val + top_down[u][1].val,
                          top_diam[u][0].val);
    }

    vector<long long> up_len(n + 1, 0), up_diam(n + 1, 0);
    long long best_save = 0;

    // Pass 2: Top-down
    for (int i = 0; i < n; ++i) {
        int u = order[i];

        // Case 1: Two edge-disjoint paths sharing vertex u (top 4 branches)
        array<long long, 4> top4 = {0, 0, 0, 0};
        auto add_branch = [&](long long val) {
            for (int k = 0; k < 4; ++k) {
                if (val > top4[k]) swap(val, top4[k]);
            }
        };
        if (u != 1) add_branch(up_len[u]);
        for (const auto& e : adj[u]) {
            if (e.to != parent[u]) {
                add_branch(e.w + down1[e.to]);
            }
        }
        best_save = max(best_save, top4[0] + top4[1] + top4[2] + top4[3]);

        // Propagate to children and evaluate Case 2 on edge (u, v)
        for (const auto& e : adj[u]) {
            int v = e.to;
            if (v == parent[u]) continue;

            long long d1 = 0, d2 = 0;
            int cnt = 0;
            for (int k = 0; k < 3 && cnt < 2; ++k) {
                if (top_down[u][k].node == v) continue;
                if (cnt == 0) d1 = top_down[u][k].val;
                else d2 = top_down[u][k].val;
                ++cnt;
            }

            long long sd = (top_diam[u][0].node == v)
                               ? top_diam[u][1].val
                               : top_diam[u][0].val;

            up_len[v] = e.w + max(up_len[u], d1);
            long long through_u =
                up_len[u] + d1 + d2 - min({up_len[u], d1, d2});
            up_diam[v] = max({up_diam[u], sd, through_u});

            // Case 2: Two vertex-disjoint paths separated by edge (u, v)
            best_save = max(best_save, sub_diam[v] + up_diam[v]);
        }
    }

    cout << 2 * total_w - best_save << "\n";
    return 0;
}
