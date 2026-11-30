#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n, m;
    if (!(cin >> n >> m)) return;

    vector<int> U(n), V(n);
    for (int i = 1; i < n; ++i) {
        cin >> U[i] >> V[i];
    }

    vector<int> calls(m + 1);
    for (int i = 1; i <= m; ++i) {
        cin >> calls[i];
    }

    vector<int> last_node(n + 1, 0), last_edge(n, 0);
    vector<int> prev_u(m + 1, 0), prev_v(m + 1, 0);
    vector<int> next_u(m + 1, 0), next_v(m + 1, 0);
    vector<int> prev_e(m + 1, 0), next_e(m + 1, 0);

    for (int i = 1; i <= m; ++i) {
        int e = calls[i];
        int u = U[e], v = V[e];

        prev_u[i] = last_node[u];
        prev_v[i] = last_node[v];

        if (prev_u[i]) {
            if (U[calls[prev_u[i]]] == u) next_u[prev_u[i]] = i;
            else next_v[prev_u[i]] = i;
        }
        if (prev_v[i]) {
            if (U[calls[prev_v[i]]] == v) next_u[prev_v[i]] = i;
            else next_v[prev_v[i]] = i;
        }

        prev_e[i] = last_edge[e];
        if (prev_e[i]) {
            next_e[prev_e[i]] = i;
        }

        last_node[u] = i;
        last_node[v] = i;
        last_edge[e] = i;
    }

    vector<long long> in_cnt(m + 1, 0), out_cnt(m + 1, 0);

    for (int i = 1; i <= m; ++i) {
        long long fu = prev_u[i] ? in_cnt[prev_u[i]] : 1;
        long long fv = prev_v[i] ? in_cnt[prev_v[i]] : 1;
        long long ov = prev_e[i] ? in_cnt[prev_e[i]] : 0;
        in_cnt[i] = fu + fv - ov;
    }

    for (int i = m; i >= 1; --i) {
        long long tu = next_u[i] ? out_cnt[next_u[i]] : 1;
        long long tv = next_v[i] ? out_cnt[next_v[i]] : 1;
        long long ov = next_e[i] ? out_cnt[next_e[i]] : 0;
        out_cnt[i] = tu + tv - ov;
    }

    for (int i = 1; i <= m; ++i) {
        long long fu = prev_u[i] ? in_cnt[prev_u[i]] : 1;
        long long fv = prev_v[i] ? in_cnt[prev_v[i]] : 1;
        long long ov_in = prev_e[i] ? in_cnt[prev_e[i]] : 0;

        long long tu = next_u[i] ? out_cnt[next_u[i]] : 1;
        long long tv = next_v[i] ? out_cnt[next_v[i]] : 1;
        long long ov_out = next_e[i] ? out_cnt[next_e[i]] : 0;

        long long ans = (fu - ov_in) * (tv - ov_out) + (fv - ov_in) * (tu - ov_out);
        cout << ans << (i == m ? "" : " ");
    }
    cout << '\n';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}