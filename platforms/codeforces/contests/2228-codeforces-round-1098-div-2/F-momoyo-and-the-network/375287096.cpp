#include <bits/stdc++.h>
using namespace std;

struct Cand {
    long long w; // sub[child]
    int len;     // dp[child] + 1
    int id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n, k;
        cin >> n >> k;

        vector<long long> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        vector<vector<int>> g(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            --u; --v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        vector<int> parent(n, -1), order;
        order.reserve(n);

        parent[0] = -2;
        order.push_back(0);

        for (int i = 0; i < n; i++) {
            int u = order[i];
            for (int v : g[u]) {
                if (v == parent[u]) continue;
                parent[v] = u;
                order.push_back(v);
            }
        }

        vector<long long> sub = a;
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            for (int v : g[u]) {
                if (parent[v] == u) {
                    sub[u] += sub[v];
                }
            }
        }

        long long total = sub[0];

        auto can = [&](long long V) -> bool {
            vector<int> dp(n, -1);

            for (int idx = n - 1; idx >= 0; idx--) {
                int u = order[idx];

                if (sub[u] >= V) dp[u] = 0;

                vector<Cand> cand;

                for (int v : g[u]) {
                    if (parent[v] != u) continue;
                    if (dp[v] < 0) continue;

                    int len = dp[v] + 1;

                    // Path starts at u and goes down into child v.
                    if (len >= k && total - sub[v] >= V) {
                        return true;
                    }

                    cand.push_back({sub[v], len, v});

                    // Downward DP transition:
                    // u is not the LCA endpoint; edge to parent and edge to v are cut.
                    if (sub[u] - sub[v] >= V) {
                        dp[u] = max(dp[u], len);
                    }
                }

                // Path passes through u using two different children.
                if ((int)cand.size() >= 2) {
                    sort(cand.begin(), cand.end(), [](const Cand& x, const Cand& y) {
                        return x.w < y.w;
                    });

                    int m = cand.size();
                    vector<long long> ws(m);
                    vector<pair<int, int>> best1(m), best2(m);
                    // pair = {len, child_id}

                    pair<int, int> b1 = {-1, -1};
                    pair<int, int> b2 = {-1, -1};

                    for (int i = 0; i < m; i++) {
                        ws[i] = cand[i].w;

                        int len = cand[i].len;
                        int id = cand[i].id;

                        if (len > b1.first) {
                            b2 = b1;
                            b1 = {len, id};
                        } else if (id != b1.second && len > b2.first) {
                            b2 = {len, id};
                        }

                        best1[i] = b1;
                        best2[i] = b2;
                    }

                    for (int i = 0; i < m; i++) {
                        long long limit = total - V - cand[i].w;

                        int pos = int(upper_bound(ws.begin(), ws.end(), limit) - ws.begin()) - 1;
                        if (pos < 0) continue;

                        auto best = best1[pos];
                        if (best.second == cand[i].id) {
                            best = best2[pos];
                        }

                        if (best.first >= 0 && best.first + cand[i].len >= k) {
                            return true;
                        }
                    }
                }
            }

            return false;
        };

        long long lo = 1, hi = total;
        long long ans = -1;

        while (lo <= hi) {
            long long mid = (lo + hi) / 2;

            if (can(mid)) {
                ans = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}