#include <cmath>
#include <iomanip>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

struct Edge {
    int to;
    int w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    vector<int> type(N + 1);
    vector<int> x1(N + 1), x2(N + 1), y(N + 1);

    for (int i = 1; i <= N; ++i) {
        cin >> type[i] >> x1[i] >> x2[i] >> y[i];
    }

    vector<vector<Edge>> adj(N + 1);
    int p1 = -1, c1 = 0; // Turnip (-1): t[p1] = 2^c1
    int p2 = -1, c2 = 0; // Free rope (-2): m = 2^c2 * t[p2]

    auto process_down = [&](int u, int target, bool is_axle) {
        if (target == -1) {
            p1 = u;
            c1 = is_axle ? -1 : 0;
        } else if (target == -2) {
            p2 = u;
            c2 = is_axle ? 1 : 0;
        } else if (target >= 1 && target <= N) {
            int v = target;
            int a_u = is_axle ? 1 : 0;         // 0 if wheel down, 1 if axle down
            int b_v = (type[v] == 1) ? 1 : 0;  // 1 if axle up, 0 if wheel up
            int w = a_u - b_v;
            adj[u].push_back({v, w});
            adj[v].push_back({u, -w});
        }
    };

    for (int i = 1; i <= N; ++i) {
        if (type[i] == 1) {
            process_down(i, x1[i], false);
            process_down(i, x2[i], false);
        } else {
            process_down(i, y[i], true);
        }
    }

    vector<int> comp(N + 1, -1);
    vector<int> exp_val(N + 1, 0);
    vector<bool> consistent;

    for (int i = 1; i <= N; ++i) {
        if (comp[i] != -1) continue;

        int cid = (int)consistent.size();
        bool ok = true;
        queue<int> q;
        comp[i] = cid;
        exp_val[i] = 0;
        q.push(i);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const auto& e : adj[u]) {
                if (comp[e.to] == -1) {
                    comp[e.to] = cid;
                    exp_val[e.to] = exp_val[u] + e.w;
                    q.push(e.to);
                } else if (exp_val[e.to] != exp_val[u] + e.w) {
                    ok = false;
                }
            }
        }
        consistent.push_back(ok);
    }

    if (!consistent[comp[p1]]) {
        cout << "No solution\n";
    } else if (comp[p1] == comp[p2]) {
        int total_exp = c1 + c2 + (exp_val[p2] - exp_val[p1]);
        double ans = ldexp(1.0, total_exp);
        cout << fixed << setprecision(4) << ans << "\n";
    } else if (consistent[comp[p2]]) {
        cout << "Any\n";
    } else {
        cout << "0.0000\n";
    }

    return 0;
}
