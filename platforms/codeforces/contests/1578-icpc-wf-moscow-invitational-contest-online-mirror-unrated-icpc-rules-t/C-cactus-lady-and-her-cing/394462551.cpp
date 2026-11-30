#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
const int NEG_INF = -1e9;

struct Edge {
    int to, id;
};

struct Solver {
    int n, m;
    vector<vector<Edge>> adj;
    vector<pair<int, int>> edges;

    // Cycle data
    vector<int> edge_cycle_id; // -1 if bridge, >= 0 if in a cycle
    vector<int> vert_cycle_id; // -1 if not in any cycle, >= 0 if in a cycle
    vector<int> vert_pos_in_cycle;
    vector<vector<int>> cycles;
    vector<int> cycle_deg3_cnt;

    // Memoization indexed by directed edge id:
    // dir_id = 2 * edge_id + (u == edges[edge_id].second ? 1 : 0)
    vector<int> memo_h;
    vector<int> memo_dp;
    vector<bool> vis_h, vis_dp;

    // Coordinates for output
    vector<pair<int, int>> ans;

    Solver(int n_, int m_) : n(n_), m(m_), adj(n_ + 1), edges(m_),
                             edge_cycle_id(m_, -1), vert_cycle_id(n_ + 1, -1),
                             vert_pos_in_cycle(n_ + 1, -1),
                             memo_h(2 * m_, 0), memo_dp(2 * m_, NEG_INF),
                             vis_h(2 * m_, false), vis_dp(2 * m_, false),
                             ans(n_ + 1) {}

    void add_edge(int u, int v, int id) {
        edges[id] = {u, v};
        adj[u].push_back({v, id});
        adj[v].push_back({u, id});
    }

    int get_dir_id(int edge_id, int u) const {
        return 2 * edge_id + (u == edges[edge_id].second ? 1 : 0);
    }

    vector<int> tin, parent_v, parent_e;
    int timer = 0;

    void dfs_cycles(int u, int pe) {
        tin[u] = ++timer;
        for (auto& e : adj[u]) {
            if (e.id == pe) continue;
            int v = e.to;
            if (!tin[v]) {
                parent_v[v] = u;
                parent_e[v] = e.id;
                dfs_cycles(v, e.id);
            } else if (tin[v] < tin[u]) {
                int cid = cycles.size();
                vector<int> cyc;
                edge_cycle_id[e.id] = cid;
                int cur = u;
                while (cur != v) {
                    cyc.push_back(cur);
                    edge_cycle_id[parent_e[cur]] = cid;
                    cur = parent_v[cur];
                }
                cyc.push_back(v);
                int deg3 = 0;
                for (int i = 0; i < (int)cyc.size(); ++i) {
                    vert_cycle_id[cyc[i]] = cid;
                    vert_pos_in_cycle[cyc[i]] = i;
                    if (adj[cyc[i]].size() > 2) deg3++;
                }
                cycles.push_back(move(cyc));
                cycle_deg3_cnt.push_back(deg3);
            }
        }
    }

    int get_ext_edge(int v, int cid) const {
        for (auto& e : adj[v]) {
            if (edge_cycle_id[e.id] != cid) {
                return e.id;
            }
        }
        return -1;
    }

    int get_h(int p, int u, int edge_id) {
        if (edge_id == -1) return 0;
        int did = get_dir_id(edge_id, u);
        if (vis_h[did]) return memo_h[did];
        vis_h[did] = true;

        if (vert_cycle_id[u] != -1 || adj[u].size() > 2) {
            return memo_h[did] = INF;
        }
        int len = 1;
        for (auto& e : adj[u]) {
            if (e.id == edge_id) continue;
            int sub = get_h(u, e.to, e.id);
            if (sub >= INF) return memo_h[did] = INF;
            len += sub;
        }
        return memo_h[did] = len;
    }

    bool up_ok(int p0, int w0, int e0, int p1, int w1, int e1) {
        if (e0 == -1 && e1 == -1) return true;
        int dp0 = (e0 == -1) ? NEG_INF : get_dp(p0, w0, e0);
        int h0  = (e0 == -1) ? 0       : get_h(p0, w0, e0);
        int dp1 = (e1 == -1) ? NEG_INF : get_dp(p1, w1, e1);
        int h1  = (e1 == -1) ? 0       : get_h(p1, w1, e1);

        return (h1 < INF && dp0 >= h1) || (h0 < INF && dp1 >= h0);
    }

    int get_dp(int p, int u, int edge_id) {
        if (edge_id == -1) return NEG_INF;
        int did = get_dir_id(edge_id, u);
        if (vis_dp[did]) return memo_dp[did];
        vis_dp[did] = true;

        if (get_h(p, u, edge_id) < INF) {
            return memo_dp[did] = INF;
        }

        int best = NEG_INF;

        // Case 1: u belongs to a cycle C
        if (vert_cycle_id[u] != -1) {
            int cid = vert_cycle_id[u];
            const auto& cyc = cycles[cid];
            int L = cyc.size();
            if (L % 2 != 0 || adj[u].size() > 3 || cycle_deg3_cnt[cid] > 4) {
                return memo_dp[did] = NEG_INF;
            }
            int k = L / 2;
            int pos = vert_pos_in_cycle[u];

            for (int step : {1, -1}) {
                auto at = [&](int idx) {
                    return cyc[(pos + idx * step % L + L) % L];
                };
                int b0 = u;
                int b1 = at(1);
                int t1 = at(k);
                int t0 = at(k + 1);

                int corner_deg3 = (adj[b0].size() > 2) + (adj[b1].size() > 2)
                                + (adj[t0].size() > 2) + (adj[t1].size() > 2);
                if (corner_deg3 != cycle_deg3_cnt[cid]) continue;

                int eb1 = get_ext_edge(b1, cid);
                int zb1 = (eb1 == -1) ? -1 : (edges[eb1].first ^ edges[eb1].second ^ b1);
                int hb1 = get_h(b1, zb1, eb1);
                if (hb1 >= INF) continue;

                int et0 = get_ext_edge(t0, cid);
                int wt0 = (et0 == -1) ? -1 : (edges[et0].first ^ edges[et0].second ^ t0);
                int et1 = get_ext_edge(t1, cid);
                int wt1 = (et1 == -1) ? -1 : (edges[et1].first ^ edges[et1].second ^ t1);

                if (up_ok(t0, wt0, et0, t1, wt1, et1)) {
                    best = max(best, -hb1);
                }
            }
            return memo_dp[did] = best;
        }

        // Case 2: u is a tree vertex (not in any cycle)
        vector<Edge> ch;
        for (auto& e : adj[u]) {
            if (e.id != edge_id) ch.push_back(e);
        }

        if (ch.size() == 1) {
            int sub = get_dp(u, ch[0].to, ch[0].id);
            if (sub > NEG_INF / 2) {
                best = min(INF, sub + 1);
            }
            return memo_dp[did] = best;
        }

        if (ch.size() == 2) {
            for (int rot = 0; rot < 2; ++rot) {
                Edge ea = ch[rot];
                Edge eb = ch[1 - rot];
                int a = ea.to, b = eb.to;

                if (vert_cycle_id[b] != -1) continue;

                vector<Edge> b_ch;
                for (auto& e : adj[b]) {
                    if (e.id != eb.id) b_ch.push_back(e);
                }
                while (b_ch.size() < 2) b_ch.push_back({-1, -1});

                for (int brot = 0; brot < 2; ++brot) {
                    Edge ew_up   = b_ch[brot];
                    Edge ew_down = b_ch[1 - brot];

                    int h_down = get_h(b, ew_down.to, ew_down.id);
                    if (h_down < INF && up_ok(u, a, ea.id, b, ew_up.to, ew_up.id)) {
                        best = max(best, -h_down);
                    }
                }
            }
        }
        return memo_dp[did] = best;
    }

    void place_hair(int p, int u, int edge_id, int x, int y, int dir) {
        int cur_p = p, cur_u = u, cur_e = edge_id, cur_y = y;
        while (cur_e != -1) {
            ans[cur_u] = {x, cur_y};
            cur_y += dir;
            int nxt_u = -1, nxt_e = -1;
            for (auto& e : adj[cur_u]) {
                if (e.id != cur_e) {
                    nxt_u = e.to;
                    nxt_e = e.id;
                    break;
                }
            }
            cur_p = cur_u;
            cur_u = nxt_u;
            cur_e = nxt_e;
        }
    }

    void reconstruct_pair(int p0, int w0, int e0, int p1, int w1, int e1, int x, int y, int dir) {
        if (e0 == -1 && e1 == -1) return;
        if (e1 == -1) {
            reconstruct(p0, w0, e0, x, y, dir);
            return;
        }
        if (e0 == -1) {
            reconstruct(p1, w1, e1, 1 - x, y, dir);
            return;
        }
        int dp0 = get_dp(p0, w0, e0);
        int h1  = get_h(p1, w1, e1);
        if (h1 < INF && dp0 >= h1) {
            reconstruct(p0, w0, e0, x, y, dir);
            place_hair(p1, w1, e1, 1 - x, y, dir);
        } else {
            reconstruct(p1, w1, e1, 1 - x, y, dir);
            place_hair(p0, w0, e0, x, y, dir);
        }
    }

    void reconstruct(int p, int u, int edge_id, int x, int y, int dir) {
        if (edge_id == -1) return;
        if (get_h(p, u, edge_id) < INF) {
            place_hair(p, u, edge_id, x, y, dir);
            return;
        }

        int target = get_dp(p, u, edge_id);

        if (vert_cycle_id[u] != -1) {
            int cid = vert_cycle_id[u];
            const auto& cyc = cycles[cid];
            int L = cyc.size();
            int k = L / 2;
            int pos = vert_pos_in_cycle[u];

            for (int step : {1, -1}) {
                auto at = [&](int idx) {
                    return cyc[(pos + idx * step % L + L) % L];
                };
                int b0 = u;
                int b1 = at(1);
                int t1 = at(k);
                int t0 = at(k + 1);

                int corner_deg3 = (adj[b0].size() > 2) + (adj[b1].size() > 2)
                                + (adj[t0].size() > 2) + (adj[t1].size() > 2);
                if (corner_deg3 != cycle_deg3_cnt[cid]) continue;

                int eb1 = get_ext_edge(b1, cid);
                int zb1 = (eb1 == -1) ? -1 : (edges[eb1].first ^ edges[eb1].second ^ b1);
                int hb1 = get_h(b1, zb1, eb1);
                if (hb1 >= INF) continue;

                int et0 = get_ext_edge(t0, cid);
                int wt0 = (et0 == -1) ? -1 : (edges[et0].first ^ edges[et0].second ^ t0);
                int et1 = get_ext_edge(t1, cid);
                int wt1 = (et1 == -1) ? -1 : (edges[et1].first ^ edges[et1].second ^ t1);

                if (up_ok(t0, wt0, et0, t1, wt1, et1) && -hb1 == target) {
                    for (int i = 0; i < k; ++i) {
                        ans[at(2 * k - i)] = {x, y + i * dir};
                        ans[at(1 + i)]     = {1 - x, y + i * dir};
                    }
                    if (eb1 != -1) {
                        place_hair(b1, zb1, eb1, 1 - x, y - dir, -dir);
                    }
                    reconstruct_pair(t0, wt0, et0, t1, wt1, et1, x, y + k * dir, dir);
                    return;
                }
            }
        }

        vector<Edge> ch;
        for (auto& e : adj[u]) {
            if (e.id != edge_id) ch.push_back(e);
        }

        ans[u] = {x, y};

        if (ch.size() == 1) {
            reconstruct(u, ch[0].to, ch[0].id, x, y + dir, dir);
            return;
        }

        for (int rot = 0; rot < 2; ++rot) {
            Edge ea = ch[rot];
            Edge eb = ch[1 - rot];
            int a = ea.to, b = eb.to;

            if (vert_cycle_id[b] != -1) continue;

            vector<Edge> b_ch;
            for (auto& e : adj[b]) {
                if (e.id != eb.id) b_ch.push_back(e);
            }
            while (b_ch.size() < 2) b_ch.push_back({-1, -1});

            for (int brot = 0; brot < 2; ++brot) {
                Edge ew_up   = b_ch[brot];
                Edge ew_down = b_ch[1 - brot];

                int h_down = get_h(b, ew_down.to, ew_down.id);
                if (h_down < INF && up_ok(u, a, ea.id, b, ew_up.to, ew_up.id) && -h_down == target) {
                    ans[b] = {1 - x, y};
                    if (ew_down.id != -1) {
                        place_hair(b, ew_down.to, ew_down.id, 1 - x, y - dir, -dir);
                    }
                    reconstruct_pair(u, a, ea.id, b, ew_up.to, ew_up.id, x, y + dir, dir);
                    return;
                }
            }
        }
    }

    void solve() {
        if (n == 1) {
            cout << "Yes\n0 0\n";
            return;
        }
        for (int i = 1; i <= n; ++i) {
            if (adj[i].size() > 3) {
                cout << "No\n";
                return;
            }
        }

        tin.assign(n + 1, 0);
        parent_v.assign(n + 1, 0);
        parent_e.assign(n + 1, -1);
        dfs_cycles(1, -1);

        for (int cid = 0; cid < (int)cycles.size(); ++cid) {
            if (cycles[cid].size() % 2 != 0 || cycle_deg3_cnt[cid] > 4) {
                cout << "No\n";
                return;
            }
        }

        // Case A: Graph has at least one cycle
        if (!cycles.empty()) {
            int cid = 0;
            const auto& cyc = cycles[cid];
            int L = cyc.size();
            int k = L / 2;

            int start_pos = 0;
            for (int i = 0; i < L; ++i) {
                if (adj[cyc[i]].size() == 3) {
                    start_pos = i;
                    break;
                }
            }

            for (int step : {1, -1}) {
                auto at = [&](int idx) {
                    return cyc[(start_pos + idx * step % L + L) % L];
                };
                int b0 = at(0);
                int b1 = at(1);
                int t1 = at(k);
                int t0 = at(k + 1);

                int corner_deg3 = (adj[b0].size() > 2) + (adj[b1].size() > 2)
                                + (adj[t0].size() > 2) + (adj[t1].size() > 2);
                if (corner_deg3 != cycle_deg3_cnt[cid]) continue;

                int eb0 = get_ext_edge(b0, cid);
                int zb0 = (eb0 == -1) ? -1 : (edges[eb0].first ^ edges[eb0].second ^ b0);
                int eb1 = get_ext_edge(b1, cid);
                int zb1 = (eb1 == -1) ? -1 : (edges[eb1].first ^ edges[eb1].second ^ b1);

                int et0 = get_ext_edge(t0, cid);
                int wt0 = (et0 == -1) ? -1 : (edges[et0].first ^ edges[et0].second ^ t0);
                int et1 = get_ext_edge(t1, cid);
                int wt1 = (et1 == -1) ? -1 : (edges[et1].first ^ edges[et1].second ^ t1);

                if (up_ok(b0, zb0, eb0, b1, zb1, eb1) && up_ok(t0, wt0, et0, t1, wt1, et1)) {
                    for (int i = 0; i < k; ++i) {
                        ans[at(2 * k - i)] = {0, i};
                        ans[at(1 + i)]     = {1, i};
                    }
                    reconstruct_pair(b0, zb0, eb0, b1, zb1, eb1, 0, -1, -1);
                    reconstruct_pair(t0, wt0, et0, t1, wt1, et1, 0, k, 1);

                    cout << "Yes\n";
                    for (int i = 1; i <= n; ++i) {
                        cout << ans[i].first << " " << ans[i].second << "\n";
                    }
                    return;
                }
            }
            cout << "No\n";
            return;
        }

        // Case B: Graph is a tree
        for (int u = 1; u <= n; ++u) {
            if (adj[u].size() == 1) {
                int v = adj[u][0].to;
                int eid = adj[u][0].id;
                if (get_dp(u, v, eid) > NEG_INF / 2) {
                    ans[u] = {0, 0};
                    reconstruct(u, v, eid, 0, 1, 1);
                    cout << "Yes\n";
                    for (int i = 1; i <= n; ++i) {
                        cout << ans[i].first << " " << ans[i].second << "\n";
                    }
                    return;
                }
            }
        }

        for (int eid = 0; eid < m; ++eid) {
            int u = edges[eid].first;
            int v = edges[eid].second;
            if (adj[u].size() <= 2 && adj[v].size() <= 2) {
                int eu = -1, wu = -1;
                for (auto& e : adj[u]) if (e.id != eid) { eu = e.id; wu = e.to; }
                int ev = -1, wv = -1;
                for (auto& e : adj[v]) if (e.id != eid) { ev = e.id; wv = e.to; }

                if (up_ok(u, wu, eu, v, wv, ev)) {
                    ans[u] = {0, 0};
                    ans[v] = {1, 0};
                    reconstruct_pair(u, wu, eu, v, wv, ev, 0, 1, 1);
                    cout << "Yes\n";
                    for (int i = 1; i <= n; ++i) {
                        cout << ans[i].first << " " << ans[i].second << "\n";
                    }
                    return;
                }
            }
        }

        cout << "No\n";
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n, m;
        cin >> n >> m;
        Solver solver(n, m);
        for (int i = 0; i < m; ++i) {
            int u, v;
            cin >> u >> v;
            solver.add_edge(u, v, i);
        }
        solver.solve();
    }
    return 0;
}