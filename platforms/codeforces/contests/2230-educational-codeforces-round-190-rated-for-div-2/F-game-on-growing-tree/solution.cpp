#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

struct Edge {
    int to, id;
};

struct Item {
    int val, from;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    int n = q + 1;
    vector<vector<Edge>> g(n + 1);

    int eid = 0;
    for (int i = 1; i <= q; i++) {
        int p;
        cin >> p;
        int v = i + 1;

        g[p].push_back({v, eid});
        g[v].push_back({p, eid ^ 1});
        eid += 2;
    }

    int m = eid;
    vector<int> prev(m, INF), cur(m, INF);

    // dp for k = 1:
    // directed edge u -> v becomes possible when vertex u exists.
    for (int u = 1; u <= n; u++) {
        for (auto e : g[u]) {
            prev[e.id] = u - 1;
        }
    }

    const int MAXK = 25; // safe for q <= 2e5
    vector<int> firstTime(MAXK + 1, INF);
    firstTime[1] = 0;

    auto add_item = [](array<Item, 3>& best, Item x) {
        for (int i = 0; i < 3; i++) {
            if (x.val < best[i].val) {
                for (int j = 2; j > i; j--) {
                    best[j] = best[j - 1];
                }
                best[i] = x;
                break;
            }
        }
    };

    vector<array<Item, 3>> best(n + 1);

    for (int k = 2; k <= MAXK; k++) {
        for (int u = 1; u <= n; u++) {
            best[u] = {Item{INF, -1}, Item{INF, -1}, Item{INF, -1}};

            for (auto e : g[u]) {
                // branch from e.to into u is reverse directed edge
                int val = prev[e.id ^ 1];
                if (val < INF) {
                    add_item(best[u], {val, e.to});
                }
            }

            // Alice starts at u.
            // Bob removes one branch, so Alice needs two branches.
            if (best[u][1].val < INF) {
                firstTime[k] = min(firstTime[k], max(u - 1, best[u][1].val));
            }
        }

        fill(cur.begin(), cur.end(), INF);
        bool any = false;

        for (int u = 1; u <= n; u++) {
            for (auto e : g[u]) {
                // For directed state u -> e.to, we cannot use neighbor e.to.
                // Need two best branches among all other neighbors.
                int cnt = 0;
                int second = INF;

                for (int i = 0; i < 3; i++) {
                    if (best[u][i].from != -1 && best[u][i].from != e.to) {
                        cnt++;
                        if (cnt == 2) {
                            second = best[u][i].val;
                            break;
                        }
                    }
                }

                if (second < INF) {
                    cur[e.id] = max(u - 1, second);
                    any = true;
                }
            }
        }

        prev.swap(cur);

        if (!any && firstTime[k] == INF) {
            break;
        }
    }

    int ans = 1;
    for (int t = 1; t <= q; t++) {
        while (ans + 1 <= MAXK && firstTime[ans + 1] <= t) {
            ans++;
        }
        cout << ans << (t == q ? '\n' : ' ');
    }

    return 0;
}