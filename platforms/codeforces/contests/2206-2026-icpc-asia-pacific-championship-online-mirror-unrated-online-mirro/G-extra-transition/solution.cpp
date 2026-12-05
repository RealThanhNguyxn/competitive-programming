#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;

static ull make_key(int a, int b) {
    if (a > b) swap(a, b);
    return (ull(a) << 32) | ull(b);
}

struct Edge {
    int u, v;
    ll sum, ep;
    bool alive;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;

        vector<ll> w(n + 1);
        for (int i = 1; i <= n; ++i) cin >> w[i];

        vector<pair<int, int>> input_edges(m);
        unordered_set<ull> original;
        original.reserve(m * 2 + 10);

        for (int i = 0; i < m; ++i) {
            int a, b;
            cin >> a >> b;
            input_edges[i] = {a, b};
            original.insert(make_key(a, b));
        }

        vector<Edge> edges;
        edges.reserve(m + n + 5);

        vector<set<int>> inc(n + 1);
        vector<int> deg(n + 1, 0);

        unordered_map<ull, vector<int>> bucket;
        bucket.reserve(m * 2 + n + 10);

        unordered_map<ull, int> cnt;
        cnt.reserve(m * 2 + n + 10);

        queue<ull> pq;
        queue<int> vq;

        auto add_edge = [&](int u, int v, ll sum, ll ep) {
            int id = (int)edges.size();
            edges.push_back({u, v, sum, ep, true});

            inc[u].insert(id);
            inc[v].insert(id);
            ++deg[u];
            ++deg[v];

            ull key = make_key(u, v);
            bucket[key].push_back(id);
            int &c = cnt[key];
            ++c;
            if (c == 2) pq.push(key);

            if (u != 1 && u != n && deg[u] == 2) vq.push(u);
            if (v != 1 && v != n && deg[v] == 2) vq.push(v);
        };

        auto remove_edge = [&](int id) {
            if (!edges[id].alive) return;
            edges[id].alive = false;

            int u = edges[id].u;
            int v = edges[id].v;

            inc[u].erase(id);
            inc[v].erase(id);
            --deg[u];
            --deg[v];

            ull key = make_key(u, v);
            --cnt[key];

            if (u != 1 && u != n && deg[u] == 2) vq.push(u);
            if (v != 1 && v != n && deg[v] == 2) vq.push(v);
        };

        for (auto [u, v] : input_edges) {
            add_edge(u, v, w[u] + w[v], 0);
        }

        ll ans = 0;

        while (!pq.empty() || !vq.empty()) {
            bool changed = false;

            // Always process all available parallel reductions first.
            while (!pq.empty()) {
                ull key = pq.front();
                pq.pop();

                auto itc = cnt.find(key);
                if (itc == cnt.end() || itc->second <= 1) continue;

                auto &vec = bucket[key];
                vector<int> ids;
                ids.reserve(itc->second);
                for (int id : vec) {
                    if (edges[id].alive) ids.push_back(id);
                }

                if ((int)ids.size() <= 1) {
                    vec = ids;
                    if (itc != cnt.end()) itc->second = (int)ids.size();
                    continue;
                }

                int u = int(key >> 32);
                int v = int(key & 0xffffffffULL);

                ll merged_ep = 0;
                for (int id : ids) {
                    merged_ep = max(merged_ep, edges[id].ep);
                }
                for (int id : ids) {
                    remove_edge(id);
                }

                vec.clear();
                add_edge(u, v, w[u] + w[v], merged_ep);
                changed = true;
            }

            if (changed) continue;

            // One series reduction.
            while (!vq.empty()) {
                int v = vq.front();
                vq.pop();

                if (v == 1 || v == n || deg[v] != 2) continue;
                if ((int)inc[v].size() != 2) continue;

                auto it = inc[v].begin();
                int e1 = *it++;
                int e2 = *it;

                if (!edges[e1].alive || !edges[e2].alive) continue;

                int x = (edges[e1].u == v ? edges[e1].v : edges[e1].u);
                int y = (edges[e2].u == v ? edges[e2].v : edges[e2].u);

                if (x == y) continue; // stale; parallel case should be handled first

                ans += edges[e1].ep + edges[e2].ep;
                ans += (edges[e1].sum - w[v]) * (edges[e2].sum - w[v]) - w[x] * w[y];

                ll new_ep = original.count(make_key(x, y)) ? 0LL : w[x] * w[y];
                ll new_sum = edges[e1].sum + edges[e2].sum - w[v];

                remove_edge(e1);
                remove_edge(e2);
                add_edge(x, y, new_sum, new_ep);

                changed = true;
                break;
            }

            if (!changed) break;
        }

        vector<int> alive_ids;
        alive_ids.reserve(edges.size());
        for (int i = 0; i < (int)edges.size(); ++i) {
            if (edges[i].alive) alive_ids.push_back(i);
        }

        if ((int)alive_ids.size() != 1) {
            cout << "bad\n";
            continue;
        }

        int root = alive_ids[0];
        int a = edges[root].u, b = edges[root].v;
        if (make_key(a, b) != make_key(1, n)) {
            cout << "bad\n";
            continue;
        }

        ans += edges[root].ep;
        cout << ans << '\n';
    }

    return 0;
}