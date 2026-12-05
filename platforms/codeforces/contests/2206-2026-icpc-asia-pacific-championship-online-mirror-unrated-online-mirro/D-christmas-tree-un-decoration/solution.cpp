#include <bits/stdc++.h>
using namespace std;

struct Info {
    long long A, B; // f(x) = max(A, B + x)
};

struct SegTree {
    static constexpr long long NEG = -(1LL << 60);
    int n;
    vector<Info> st;

    static Info id() {
        return {NEG, 0};
    }

    static Info merge_info(const Info& L, const Info& R) {
        // F = L o R
        return {max(L.A, L.B + R.A), L.B + R.B};
    }

    SegTree() : n(0) {}

    explicit SegTree(const vector<Info>& base) {
        build(base);
    }

    void build(const vector<Info>& base) {
        int m = (int)base.size();
        n = 1;
        while (n < m) n <<= 1;
        st.assign(2 * n, id());
        for (int i = 0; i < m; ++i) st[n + i] = base[i];
        for (int i = n - 1; i >= 1; --i) {
            st[i] = merge_info(st[i << 1], st[i << 1 | 1]);
        }
    }

    void set_val(int p, Info v) {
        p += n;
        st[p] = v;
        for (p >>= 1; p >= 1; p >>= 1) {
            st[p] = merge_info(st[p << 1], st[p << 1 | 1]);
            if (p == 1) break;
        }
    }

    Info query(int l, int r) const {
        Info left = id(), right = id();
        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) left = merge_info(left, st[l++]);
            if (!(r & 1)) right = merge_info(st[r--], right);
        }
        return merge_info(left, right);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;

        vector<int> parent(n + 1, 0);
        vector<vector<int>> children(n + 1);

        for (int v = 2; v <= n; ++v) {
            cin >> parent[v];
            children[parent[v]].push_back(v);
        }

        vector<long long> a(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];

        // Initial DP, subtree size, heavy child.
        // Since p_i < i, processing from n down to 1 is already bottom-up.
        vector<int> sz(n + 1, 0), heavy(n + 1, 0);
        vector<long long> b(n + 1, 0), dp(n + 1, 0);

        for (int u = n; u >= 1; --u) {
            sz[u] = 1;
            long long sum_dp = 0;
            int best = 0, best_sz = -1;

            for (int v : children[u]) {
                sz[u] += sz[v];
                sum_dp += dp[v];
                if (sz[v] > best_sz) {
                    best_sz = sz[v];
                    best = v;
                }
            }

            heavy[u] = best;
            b[u] = sum_dp - (best ? dp[best] : 0LL);
            dp[u] = max(a[u], sum_dp);
        }

        // HLD decomposition: assign head and position.
        vector<int> head(n + 1, 0), pos(n + 1, -1), end_pos(n + 1, -1), base(n);
        int timer = 0;

        for (int u = 1; u <= n; ++u) {
            if (u == 1 || heavy[parent[u]] != u) {
                int h = u;
                for (int v = u; v != 0; v = heavy[v]) {
                    head[v] = h;
                    pos[v] = timer;
                    base[timer] = v;
                    end_pos[h] = timer;
                    ++timer;
                }
            }
        }

        vector<Info> init(n);
        for (int i = 0; i < n; ++i) {
            int u = base[i];
            init[i] = {a[u], b[u]};
        }

        SegTree seg(init);

        auto chain_dp = [&](int h) -> long long {
            Info res = seg.query(pos[h], end_pos[h]);
            return max(res.A, res.B);
        };

        cout << dp[1] << '\n';

        while (q--) {
            int u;
            long long x;
            cin >> u >> x;

            a[u] = x;
            seg.set_val(pos[u], {a[u], b[u]});

            int h = head[u];
            while (true) {
                long long new_dp = chain_dp(h);
                long long delta = new_dp - dp[h];
                if (delta == 0) break;

                dp[h] = new_dp;
                if (h == 1) break;

                int p = parent[h];
                b[p] += delta;
                seg.set_val(pos[p], {a[p], b[p]});
                h = head[p];
            }

            cout << dp[1] << '\n';
        }
    }

    return 0;
}