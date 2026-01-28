#include <bits/stdc++.h>
using namespace std;

using ll = long long;
static const ll INF = (ll)4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        ll p, q;
        cin >> n >> p >> q;

        vector<ll> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        vector<vector<int>> g(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            --u; --v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        ll total = 0;
        for (ll x : a) total += x;

        if (total == 0 || q == 0) {
            cout << 0 << "\n";
            continue;
        }

        // root tree at 0
        vector<int> parent(n, -1), order;
        order.reserve(n);
        parent[0] = 0;

        vector<int> st;
        st.push_back(0);
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            order.push_back(v);
            for (int to : g[v]) {
                if (to == parent[v]) continue;
                parent[to] = v;
                st.push_back(to);
            }
        }

        // subtree sums
        vector<ll> sub = a;
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            int v = order[i];
            for (int to : g[v]) {
                if (to == parent[v]) continue;
                sub[v] += sub[to];
            }
        }

        // sum of component containing u after removing edge (v,u)
        auto comp_sum_on_u_side = [&](int v, int u) -> ll {
            if (parent[v] == u) return total - sub[v]; // u is parent
            return sub[u];                              // u is child
        };

        // dp[u][v]: sum of component containing v after removing edge (v,u)
        auto dp_uv = [&](int v, int u) -> ll {
            if (parent[v] == u) return sub[v];         // u is parent
            return total - sub[u];                     // u is child
        };

        // alive vertices initially
        vector<char> alive(n, 1);
        for (int v = 0; v < n; v++) {
            if (a[v] > 0) continue;
            int cntPos = 0;
            for (int u : g[v]) if (comp_sum_on_u_side(v, u) > 0) cntPos++;
            if (cntPos <= 1) alive[v] = 0;
        }

        // degree in A (alive-induced tree)
        vector<int> degAlive(n, 0);
        for (int v = 0; v < n; v++) if (alive[v]) {
            int d = 0;
            for (int u : g[v]) if (alive[u]) d++;
            degAlive[v] = d;
        }

        // zero[v] = min over neighbors u of dp[u][v], with special case
        vector<ll> zero(n, INF);
        for (int v = 0; v < n; v++) {
            for (int u : g[v]) zero[v] = min(zero[v], dp_uv(v, u));
            if (alive[v] && a[v] == 0 && degAlive[v] == 2) zero[v] = 0;
        }

        // case: do 0 moves
        ll cntPosInit = 0;
        for (ll x : a) if (x > 0) cntPosInit++;
        ll best = q * cntPosInit;

        sort(zero.begin(), zero.end());

        // do k moves where k = zero[i-1], eat remaining (n-i) vertices
        for (int i = 1; i <= n - 1; i++) {
            ll k = zero[i - 1];
            best = min(best, k * p + (ll)(n - i) * q);
        }

        cout << best << "\n";
    }
    return 0;
}
