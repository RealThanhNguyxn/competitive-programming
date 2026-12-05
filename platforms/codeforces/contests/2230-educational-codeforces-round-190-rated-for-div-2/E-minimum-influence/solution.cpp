#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct SparseTable {
    int n;
    vector<int> lg;
    vector<vector<ll>> st;

    SparseTable() {}

    SparseTable(const vector<ll>& a) {
        n = (int)a.size();
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;

        int K = lg[n] + 1;
        st.assign(K, vector<ll>(n));
        st[0] = a;

        for (int k = 1; k < K; k++) {
            int len = 1 << k;
            int half = len >> 1;
            for (int i = 0; i + len <= n; i++) {
                st[k][i] = min(st[k - 1][i], st[k - 1][i + half]);
            }
        }
    }

    ll query(int l, int r) const {
        int len = r - l + 1;
        int k = lg[len];
        return min(st[k][l], st[k][r - (1 << k) + 1]);
    }
};

struct Range {
    int l, r;
    int type;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> p(n), c(n);
    for (int &x : p) cin >> x;
    for (int &x : c) cin >> x;

    vector<pair<int, int>> pts;
    pts.reserve(n);

    for (int i = 0; i < n; i++) {
        pts.push_back({p[i], c[i]});
    }

    sort(pts.begin(), pts.end());

    vector<ll> P, C;

    int bestC = INT_MAX;
    for (auto [x, y] : pts) {
        if (y < bestC) {
            P.push_back(x);
            C.push_back(y);
            bestC = y;
        }
    }

    int k = (int)P.size();

    vector<ll> negC(k), sumPC(k);
    for (int i = 0; i < k; i++) {
        negC[i] = -C[i];
        sumPC[i] = P[i] + C[i];
    }

    SparseTable rmq(sumPC);

    int m;
    cin >> m;

    vector<int> tp(m), tc(m), d(m);
    for (int &x : tp) cin >> x;
    for (int &x : tc) cin >> x;
    for (int &x : d) cin >> x;

    const ll INF = (ll)4e18;

    for (int qi = 0; qi < m; qi++) {
        ll A = tp[qi];
        ll B = tc[qi];
        ll U = A + d[qi];
        ll V = B + d[qi];

        int pa = lower_bound(P.begin(), P.end(), A) - P.begin();
        int pu = lower_bound(P.begin(), P.end(), U) - P.begin();

        vector<Range> pranges = {
            {0, pa - 1, 0},      // p contribution = 0
            {pa, pu - 1, 1},     // p contribution = P[i]
            {pu, k - 1, 2}       // p contribution = U
        };

        int chighEnd = upper_bound(negC.begin(), negC.end(), -V) - negC.begin();
        int clowStart = upper_bound(negC.begin(), negC.end(), -B) - negC.begin();

        vector<Range> cranges = {
            {0, chighEnd - 1, 2},        // c contribution = V
            {chighEnd, clowStart - 1, 1},// c contribution = C[i]
            {clowStart, k - 1, 0}        // c contribution = 0
        };

        ll ans = INF;

        for (auto pr : pranges) {
            if (pr.l > pr.r) continue;

            for (auto cr : cranges) {
                if (cr.l > cr.r) continue;

                int l = max(pr.l, cr.l);
                int r = min(pr.r, cr.r);
                if (l > r) continue;

                ll val = 0;

                if (pr.type == 1 && cr.type == 1) {
                    val = rmq.query(l, r);
                } else {
                    if (pr.type == 0) {
                        val += 0;
                    } else if (pr.type == 1) {
                        val += P[l];
                    } else {
                        val += U;
                    }

                    if (cr.type == 0) {
                        val += 0;
                    } else if (cr.type == 1) {
                        val += C[r];
                    } else {
                        val += V;
                    }
                }

                ans = min(ans, val);
            }
        }

        cout << ans << '\n';
    }

    return 0;
}