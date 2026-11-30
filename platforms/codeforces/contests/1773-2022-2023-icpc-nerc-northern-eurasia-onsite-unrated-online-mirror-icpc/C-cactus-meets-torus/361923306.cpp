#include <bits/stdc++.h>
using namespace std;

struct Frame {
    int v;
    int parentEdge;
    int it;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n, m;
        cin >> n >> m;
        if (!cin) return 0;
        if (n == 0 && m == 0) break;

        vector<pair<int,int>> edges; // (u,v) by edge id
        edges.reserve(100000);

        vector<vector<pair<int,int>>> adj(n + 1);

        auto add_edge = [&](int u, int v) {
            int id = (int)edges.size();
            edges.push_back({u, v});
            adj[u].push_back({v, id});
            adj[v].push_back({u, id});
        };

        // Input: m paths, each edge appears exactly once overall (given).
        for (int i = 0; i < m; i++) {
            int s; cin >> s;
            vector<int> p(s);
            for (int j = 0; j < s; j++) cin >> p[j];
            for (int j = 0; j + 1 < s; j++) add_edge(p[j], p[j+1]);
        }

        int E = (int)edges.size();
        vector<char> inCycleEdge(E, 0);

        // Find all cycles in cactus using iterative DFS with stack-state (0/1/2)
        vector<int> parent(n + 1, -1), parentEdge(n + 1, -1), state(n + 1, 0);
        vector<vector<int>> cycles;
        cycles.reserve(n);

        for (int start = 1; start <= n; start++) {
            if (state[start] != 0) continue;
            vector<Frame> st;
            st.push_back({start, -1, 0});
            parent[start] = -1;
            parentEdge[start] = -1;
            state[start] = 1;

            while (!st.empty()) {
                Frame &fr = st.back();
                int v = fr.v;

                if (fr.it == (int)adj[v].size()) {
                    state[v] = 2;
                    st.pop_back();
                    continue;
                }

                auto [to, eid] = adj[v][fr.it++];
                if (eid == fr.parentEdge) continue;

                if (state[to] == 0) {
                    parent[to] = v;
                    parentEdge[to] = eid;
                    state[to] = 1;
                    st.push_back({to, eid, 0});
                } else if (state[to] == 1) {
                    // back-edge v -> to (to is ancestor in current stack)
                    // collect cycle vertices along parent pointers from v up to to
                    vector<int> cyc;
                    cyc.push_back(to);
                    int cur = v;
                    while (cur != to) {
                        cyc.push_back(cur);
                        inCycleEdge[parentEdge[cur]] = 1;
                        cur = parent[cur];
                    }
                    inCycleEdge[eid] = 1;
                    cycles.push_back(std::move(cyc));
                }
            }
        }

        int k = (int)cycles.size();
        if (k == 0) {
            cout << "Yes\n";
            continue;
        }

        // cv[v] = how many cycles contain vertex v
        vector<int> cv(n + 1, 0);
        for (auto &cyc : cycles) {
            for (int v : cyc) cv[v]++;
        }

        // Case: exists a cycle that intersects all other cycles
        bool ok = false;
        for (auto &cyc : cycles) {
            long long sumCv = 0;
            for (int v : cyc) sumCv += cv[v];
            long long len = (long long)cyc.size();
            if (sumCv == (long long)k + len - 1) { // tutorial criterion
                ok = true;
                break;
            }
        }
        if (ok) {
            cout << "Yes\n";
            continue;
        }

        // Build block-cut tree:
        // nodes 1..n are original vertices
        // nodes n+1..n+k are "cycle nodes", connect to all vertices in that cycle
        int N = n + k;
        vector<vector<int>> bt(N + 1);

        auto add_bt_edge = [&](int a, int b) {
            bt[a].push_back(b);
            bt[b].push_back(a);
        };

        // add bridge edges (edges not in any cycle)
        for (int id = 0; id < E; id++) {
            if (inCycleEdge[id]) continue;
            auto [u, v] = edges[id];
            add_bt_edge(u, v);
        }

        // add cycle nodes
        for (int i = 0; i < k; i++) {
            int cnode = n + 1 + i;
            for (int v : cycles[i]) add_bt_edge(cnode, v);
        }

        // Special nodes are cycle nodes: n+1..n+k
        vector<int> specials;
        specials.reserve(k);
        for (int i = 0; i < k; i++) specials.push_back(n + 1 + i);

        auto bfs = [&](int src) {
            vector<int> dist(N + 1, -1), par(N + 1, -1);
            deque<int> q;
            dist[src] = 0;
            q.push_back(src);
            while (!q.empty()) {
                int v = q.front(); q.pop_front();
                for (int to : bt[v]) if (dist[to] == -1) {
                    dist[to] = dist[v] + 1;
                    par[to] = v;
                    q.push_back(to);
                }
            }
            return pair<vector<int>, vector<int>>(std::move(dist), std::move(par));
        };

        // Find diameter endpoints among specials
        int s0 = specials[0];
        auto [d0, p0] = bfs(s0);
        int a = s0;
        for (int s : specials) if (d0[s] > d0[a]) a = s;

        auto [da, pa] = bfs(a);
        int b = a;
        for (int s : specials) if (da[s] > da[b]) b = s;

        // Retrieve path a->b using pa[]
        vector<char> onPath(N + 1, 0);
        int cur = b;
        while (cur != -1) {
            onPath[cur] = 1;
            if (cur == a) break;
            cur = pa[cur];
        }

        // Check every special within distance <= 1 to the path
        bool ok2 = true;
        for (int s : specials) {
            if (onPath[s]) continue;
            bool near = false;
            for (int to : bt[s]) {
                if (onPath[to]) { near = true; break; }
            }
            if (!near) { ok2 = false; break; }
        }

        cout << (ok2 ? "Yes\n" : "No\n");
    }

    return 0;
}
