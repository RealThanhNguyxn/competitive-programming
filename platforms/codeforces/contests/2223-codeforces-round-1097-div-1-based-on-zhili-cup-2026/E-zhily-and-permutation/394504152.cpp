#include <bits/stdc++.h>
using namespace std;

struct FastRMQ {
    int n, LOG;
    vector<int> st;
    const vector<int>* arr;

    void init(const vector<int>& a) {
        arr = &a;
        n = (int)a.size() - 1;
        LOG = 32 - __builtin_clz(max(1, n));
        st.resize(LOG * (n + 1));
        for (int i = 1; i <= n; ++i) st[i] = i;
        for (int k = 1; k < LOG; ++k) {
            int len = 1 << (k - 1);
            int* cur = &st[k * (n + 1)];
            const int* prv = &st[(k - 1) * (n + 1)];
            for (int i = 1; i + (1 << k) - 1 <= n; ++i) {
                int u = prv[i];
                int v = prv[i + len];
                cur[i] = ((*arr)[u] > (*arr)[v]) ? u : v;
            }
        }
    }

    inline int query(int l, int r) const {
        int L = l + 1, R = r - 1;
        int k = 31 - __builtin_clz(R - L + 1);
        const int* row = &st[k * (n + 1)];
        int u = row[L];
        int v = row[R - (1 << k) + 1];
        return ((*arr)[u] > (*arr)[v]) ? u : v;
    }
};

struct Point2D {
    int x, y, dmin, id;
    bool operator<(const Point2D& o) const {
        if (x != o.x) return x < o.x;
        return y < o.y;
    }
};

struct Bucket2D {
    vector<Point2D> pts;
    vector<int> xs;
    int k = 0;
    vector<vector<int>> ys;
    vector<vector<pair<int, int>>> seg;

    void build() {
        k = (int)pts.size();
        if (k <= 16) return;
        sort(pts.begin(), pts.end());
        xs.resize(k);
        for (int i = 0; i < k; ++i) xs[i] = pts[i].x;
        ys.resize(2 * k);
        seg.resize(2 * k);
        for (int i = 0; i < k; ++i) {
            ys[k + i] = {pts[i].y};
            seg[k + i] = {{0, 0}, {pts[i].dmin, pts[i].id}};
        }
        for (int i = k - 1; i >= 1; --i) {
            const auto& L = ys[2 * i];
            const auto& R = ys[2 * i + 1];
            int cL = (int)L.size(), cR = (int)R.size();
            int c = cL + cR;
            ys[i].resize(c);
            seg[i].resize(2 * c);
            int p1 = 0, p2 = 0, p = 0;
            const auto& sL = seg[2 * i];
            const auto& sR = seg[2 * i + 1];
            auto& cur_y = ys[i];
            auto& cur_s = seg[i];
            while (p1 < cL && p2 < cR) {
                if (L[p1] <= R[p2]) {
                    cur_y[p] = L[p1];
                    cur_s[c + p] = sL[cL + p1];
                    ++p1; ++p;
                } else {
                    cur_y[p] = R[p2];
                    cur_s[c + p] = sR[cR + p2];
                    ++p2; ++p;
                }
            }
            while (p1 < cL) {
                cur_y[p] = L[p1];
                cur_s[c + p] = sL[cL + p1];
                ++p1; ++p;
            }
            while (p2 < cR) {
                cur_y[p] = R[p2];
                cur_s[c + p] = sR[cR + p2];
                ++p2; ++p;
            }
            for (int j = c - 1; j >= 1; --j) {
                cur_s[j] = min(cur_s[2 * j], cur_s[2 * j + 1]);
            }
        }
    }

    inline int query(int x1, int x2, int y1, int y2) const {
        if (k == 1) return pts[0].id;
        if (k <= 16) {
            int best_d = INT_MAX, best_id = -1;
            for (const auto& p : pts) {
                if (p.x >= x1 && p.x <= x2 && p.y >= y1 && p.y <= y2) {
                    if (p.dmin < best_d) {
                        best_d = p.dmin;
                        best_id = p.id;
                    }
                }
            }
            return best_id;
        }
        int lx = (int)(lower_bound(xs.begin(), xs.end(), x1) - xs.begin());
        int rx = (int)(upper_bound(xs.begin(), xs.end(), x2) - xs.begin());
        pair<int, int> ans = {INT_MAX, -1};
        auto query_node = [&](int u) {
            const auto& vy = ys[u];
            int c = (int)vy.size();
            int ly = (int)(lower_bound(vy.begin(), vy.end(), y1) - vy.begin());
            if (ly == c || vy[ly] > y2) return;
            const auto& s = seg[u];
            if (ly + 1 == c || vy[ly + 1] > y2) {
                ans = min(ans, s[c + ly]);
                return;
            }
            int ry = (int)(upper_bound(vy.begin() + ly, vy.end(), y2) - vy.begin());
            for (ly += c, ry += c; ly < ry; ly >>= 1, ry >>= 1) {
                if (ly & 1) ans = min(ans, s[ly++]);
                if (ry & 1) ans = min(ans, s[--ry]);
            }
        };
        for (lx += k, rx += k; lx < rx; lx >>= 1, rx >>= 1) {
            if (lx & 1) query_node(lx++);
            if (rx & 1) query_node(--rx);
        }
        return ans.second;
    }
};

struct AuxTreeHLD {
    int n, root;
    vector<int> par, dep, sz, heavy, head, tin, tout, ver;
    vector<int> head_edge, next_edge, st;

    void build(int n_, int root_, const vector<int>& par_) {
        n = n_;
        root = root_;
        par = par_;
        dep.assign(n + 2, 0);
        sz.assign(n + 2, 1);
        heavy.assign(n + 2, -1);
        head.assign(n + 2, 0);
        tin.assign(n + 2, 0);
        tout.assign(n + 2, 0);
        ver.assign(n + 3, 0);
        head_edge.assign(n + 2, -1);
        next_edge.assign(n + 2, -1);

        if (root == 0) {
            for (int i = 1; i <= n; ++i) {
                int u = par[i];
                dep[i] = dep[u] + 1;
                next_edge[i] = head_edge[u];
                head_edge[u] = i;
            }
            for (int i = n; i >= 1; --i) {
                int u = par[i];
                sz[u] += sz[i];
                if (heavy[u] == -1 || sz[i] > sz[heavy[u]]) heavy[u] = i;
            }
        } else {
            for (int i = n; i >= 1; --i) {
                int u = par[i];
                dep[i] = dep[u] + 1;
                next_edge[i] = head_edge[u];
                head_edge[u] = i;
            }
            for (int i = 1; i <= n; ++i) {
                int u = par[i];
                sz[u] += sz[i];
                if (heavy[u] == -1 || sz[i] > sz[heavy[u]]) heavy[u] = i;
            }
        }

        int timer = 0;
        st.clear();
        st.reserve(n + 2);
        head[root] = root;
        st.push_back(root);
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            tin[u] = ++timer;
            tout[u] = tin[u] + sz[u] - 1;
            ver[timer] = u;
            int hv = heavy[u];
            for (int v = head_edge[u]; v != -1; v = next_edge[v]) {
                if (v != hv) {
                    head[v] = v;
                    st.push_back(v);
                }
            }
            if (hv != -1) {
                head[hv] = head[u];
                st.push_back(hv);
            }
        }
    }

    inline int get_anc(int u, int d) const {
        while (d > dep[u] - dep[head[u]]) {
            d -= dep[u] - dep[head[u]] + 1;
            u = par[head[u]];
        }
        return ver[tin[u] - d];
    }

    inline int max_steps_ge(int u, int lim_u) const {
        int cu = u;
        while (head[cu] >= lim_u) {
            cu = par[head[cu]];
        }
        if (cu < lim_u) return dep[u] - dep[cu] - 1;
        int pos = (int)(lower_bound(ver.begin() + tin[head[cu]], ver.begin() + tin[cu] + 1, lim_u) - ver.begin());
        int top_u = ver[pos];
        return dep[u] - dep[top_u];
    }

    inline int max_steps_le(int v, int lim_v) const {
        int cv = v;
        while (head[cv] <= lim_v) {
            cv = par[head[cv]];
        }
        if (cv > lim_v) return dep[v] - dep[cv] - 1;
        int pos = (int)(lower_bound(ver.begin() + tin[head[cv]], ver.begin() + tin[cv] + 1, lim_v, greater<int>()) - ver.begin());
        int top_v = ver[pos];
        return dep[v] - dep[top_v];
    }
};

struct SegNode {
    long long pref, suff, best;
    bool all_ones;
};

inline SegNode make_node(long long w) {
    if (w == 0) return {0, 0, 0, false};
    return {w, w, w, true};
}

inline SegNode merge_node(const SegNode& L, const SegNode& R) {
    SegNode res;
    res.all_ones = L.all_ones && R.all_ones;
    res.pref = L.all_ones ? (L.pref + R.pref) : L.pref;
    res.suff = R.all_ones ? (R.suff + L.suff) : R.suff;
    res.best = max({L.best, R.best, L.suff + R.pref});
    return res;
}

void solve() {
    int n, m;
    if (!(cin >> n >> m)) return;
    vector<int> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];
    vector<long long> p(n);
    for (int i = 0; i < n; ++i) cin >> p[i];

    FastRMQ rmqA, rmqB;
    rmqA.init(a);
    rmqB.init(b);

    auto build_cartesian = [&](const vector<int>& arr, vector<int>& L, vector<int>& R) {
        L.assign(n + 2, 0);
        R.assign(n + 2, n + 1);
        vector<int> st;
        st.reserve(n);
        for (int i = 1; i <= n; ++i) {
            while (!st.empty() && arr[st.back()] < arr[i]) st.pop_back();
            if (!st.empty()) L[i] = st.back();
            st.push_back(i);
        }
        st.clear();
        for (int i = n; i >= 1; --i) {
            while (!st.empty() && arr[st.back()] < arr[i]) st.pop_back();
            if (!st.empty()) R[i] = st.back();
            st.push_back(i);
        }
    };

    vector<int> La, Ra, Lb, Rb;
    build_cartesian(a, La, Ra);
    build_cartesian(b, Lb, Rb);

    int V = 2 * n + 1;
    vector<int> parL(V + 1, 0);
    auto enc = [&](int u, int typ) {
        return u == 0 ? 1 : (2 * u + typ);
    };

    for (int u = 1; u <= n; ++u) {
        int p0 = enc(La[u], 0);
        if (u + 1 < Ra[u] && Ra[u] <= n) {
            int v_star = rmqB.query(u, Ra[u]);
            int l1 = Lb[v_star], r1 = Ra[u];
            if (1 <= l1 && l1 + 1 < r1 && La[r1] < l1 && r1 < Rb[l1]) {
                if (rmqA.query(l1, r1) == u && rmqB.query(l1, r1) == v_star) {
                    p0 = enc(l1, 1);
                }
            }
        }
        parL[enc(u, 0)] = p0;

        int p1 = enc(Lb[u], 1);
        if (u + 1 < Rb[u] && Rb[u] <= n) {
            int v_star = rmqA.query(u, Rb[u]);
            int l1 = La[v_star], r1 = Rb[u];
            if (1 <= l1 && l1 + 1 < r1 && Lb[r1] < l1 && r1 < Ra[l1]) {
                if (rmqA.query(l1, r1) == v_star && rmqB.query(l1, r1) == u) {
                    p1 = enc(l1, 0);
                }
            }
        }
        parL[enc(u, 1)] = p1;
    }

    vector<int> depL(V + 1, 0), szL(V + 1, 1), heavyL(V + 1, 0), headL(V + 1, 0), tinL(V + 1, 0), verL(V + 1, 0);
    vector<int> head_edge(V + 1, 0), next_edge(V + 1, 0);
    for (int v = 2; v <= V; ++v) {
        int u = parL[v];
        depL[v] = depL[u] + 1;
        next_edge[v] = head_edge[u];
        head_edge[u] = v;
    }
    for (int v = V; v >= 2; --v) {
        int u = parL[v];
        szL[u] += szL[v];
        if (szL[v] > szL[heavyL[u]]) heavyL[u] = v;
    }
    int timerL = 0;
    {
        vector<int> st;
        st.reserve(V);
        headL[1] = 1;
        st.push_back(1);
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            tinL[u] = ++timerL;
            verL[timerL] = u;
            int hv = heavyL[u];
            for (int v = head_edge[u]; v != 0; v = next_edge[v]) {
                if (v != hv) {
                    headL[v] = v;
                    st.push_back(v);
                }
            }
            if (hv != 0) {
                headL[hv] = headL[u];
                st.push_back(hv);
            }
        }
    }

    auto get_anc_L = [&](int u, int d) {
        while (d > depL[u] - depL[headL[u]]) {
            d -= depL[u] - depL[headL[u]] + 1;
            u = parL[headL[u]];
        }
        return verL[tinL[u] - d];
    };

    AuxTreeHLD tLa, tRb, tLb, tRa;
    tLa.build(n, 0, La);
    tRb.build(n, n + 1, Rb);
    tLb.build(n, 0, Lb);
    tRa.build(n, n + 1, Ra);

    struct BItem { int i, j; };
    vector<BItem> valid_B0, valid_B1;
    valid_B0.reserve(2 * n);
    valid_B1.reserve(2 * n);
    int offset = n + 2;
    vector<Bucket2D> buckets0(2 * n + 5), buckets1(2 * n + 5);
    vector<int> flip0_id(n + 1, -1), flip1_id(n + 1, -1);

    auto try_add_B0 = [&](int i, int j, bool is_flip) {
        int u1 = La[i], v1 = Rb[j];
        if (!(1 <= u1 && v1 <= n && u1 + 1 < v1 && Lb[v1] <= u1 && v1 <= Ra[u1])) return;
        if (rmqA.query(u1, v1) != i || rmqB.query(u1, v1) != j) return;
        int u = u1, v = v1, M = 1;
        while (true) {
            int lim_u = max(1, Lb[v]);
            int lim_v = min(n, Ra[u]);
            if (La[u] < lim_u || Rb[v] > lim_v) break;
            int sa = tLa.max_steps_ge(u, lim_u);
            int sb = tRb.max_steps_le(v, lim_v);
            int S = min(sa, sb);
            if (S == 0) break;
            M += S;
            u = tLa.get_anc(u, S);
            v = tRb.get_anc(v, S);
        }
        int id = (int)valid_B0.size();
        valid_B0.push_back({i, j});
        if (is_flip) flip0_id[i] = id;
        if (M >= 3) {
            int dmin = tLa.dep[i] - M;
            int delta = tLa.dep[i] - tRb.dep[j] + offset;
            buckets0[delta].pts.push_back({tLa.tin[i], tRb.tin[j], dmin, id});
        }
    };

    for (int i = 1; i <= n; ++i) {
        for (int j = max(1, i - 1); j <= min(n, i + 1); ++j) try_add_B0(i, j, false);
        if (La[i] >= 1 && La[i] + 1 < i) {
            int j = rmqB.query(La[i], i);
            if (j < i - 1) try_add_B0(i, j, true);
        }
    }
    for (auto& bkt : buckets0) if (!bkt.pts.empty()) bkt.build();

    auto try_add_B1 = [&](int i, int j, bool is_flip) {
        int u1 = Lb[j], v1 = Ra[i];
        if (!(1 <= u1 && v1 <= n && u1 + 1 < v1 && La[v1] <= u1 && v1 <= Rb[u1])) return;
        if (rmqA.query(u1, v1) != i || rmqB.query(u1, v1) != j) return;
        int u = u1, v = v1, M = 1;
        while (true) {
            int lim_u = max(1, La[v]);
            int lim_v = min(n, Rb[u]);
            if (Lb[u] < lim_u || Ra[v] > lim_v) break;
            int sb = tLb.max_steps_ge(u, lim_u);
            int sa = tRa.max_steps_le(v, lim_v);
            int S = min(sa, sb);
            if (S == 0) break;
            M += S;
            u = tLb.get_anc(u, S);
            v = tRa.get_anc(v, S);
        }
        int id = (int)valid_B1.size();
        valid_B1.push_back({i, j});
        if (is_flip) flip1_id[j] = id;
        if (M >= 3) {
            int dmin = tLb.dep[j] - M;
            int delta = tLb.dep[j] - tRa.dep[i] + offset;
            buckets1[delta].pts.push_back({tLb.tin[j], tRa.tin[i], dmin, id});
        }
    };

    for (int j = 1; j <= n; ++j) {
        for (int i = max(1, j - 1); i <= min(n, j + 1); ++i) try_add_B1(i, j, false);
        if (Lb[j] >= 1 && Lb[j] + 1 < j) {
            int i = rmqA.query(Lb[j], j);
            if (i < j - 1) try_add_B1(i, j, true);
        }
    }
    for (auto& bkt : buckets1) if (!bkt.pts.empty()) bkt.build();

    int sz0 = (int)valid_B0.size(), sz1 = (int)valid_B1.size();
    vector<int> w_end0(sz0), w_end1(sz1);

    auto get_wend0 = [&](int l, int r) {
        int i2 = rmqA.query(l, r);
        int j2 = rmqB.query(l, r);
        if (abs(i2 - j2) <= 1) return enc(l, 0);
        if (i2 > j2) return w_end0[flip0_id[i2]];
        int i3 = rmqA.query(i2, j2);
        int j3 = rmqB.query(i2, j2);
        if (abs(i3 - j3) <= 1) return enc(i2, 0);
        if (i3 > j3) return w_end0[flip0_id[i3]];
        int delta = tLa.dep[i2] - tRb.dep[j2] + offset;
        int id = buckets0[delta].query(tLa.tin[i2], tLa.tout[i2], tRb.tin[j2], tRb.tout[j2]);
        return w_end0[id];
    };

    auto get_wend1 = [&](int l, int r) {
        int i2 = rmqA.query(l, r);
        int j2 = rmqB.query(l, r);
        if (abs(i2 - j2) <= 1) return enc(l, 1);
        if (j2 > i2) return w_end1[flip1_id[j2]];
        int i3 = rmqA.query(j2, i2);
        int j3 = rmqB.query(j2, i2);
        if (abs(i3 - j3) <= 1) return enc(j2, 1);
        if (j3 > i3) return w_end1[flip1_id[j3]];
        int delta = tLb.dep[j2] - tRa.dep[i2] + offset;
        int id = buckets1[delta].query(tLb.tin[j2], tLb.tout[j2], tRa.tin[i2], tRa.tout[i2]);
        return w_end1[id];
    };

    vector<vector<pair<int, int>>> by_len(n + 1);
    for (int id = 0; id < sz0; ++id) {
        int len = abs(valid_B0[id].i - valid_B0[id].j);
        by_len[len].push_back({0, id});
    }
    for (int id = 0; id < sz1; ++id) {
        int len = abs(valid_B1[id].i - valid_B1[id].j);
        by_len[len].push_back({1, id});
    }
    for (int len = 0; len <= n; ++len) {
        for (auto [typ, id] : by_len[len]) {
            if (typ == 0) {
                int i = valid_B0[id].i, j = valid_B0[id].j;
                if (len <= 1) {
                    w_end0[id] = enc(La[i], 0);
                } else {
                    w_end0[id] = get_wend1(j, i);
                }
            } else {
                int i = valid_B1[id].i, j = valid_B1[id].j;
                if (len <= 1) {
                    w_end1[id] = enc(Lb[j], 1);
                } else {
                    w_end1[id] = get_wend0(i, j);
                }
            }
        }
    }

    int S_N = 1;
    while (S_N <= V) S_N <<= 1;
    vector<SegNode> segL(2 * S_N, make_node(0));
    for (int u = 1; u < n; ++u) {
        segL[S_N + tinL[enc(u, 0)]] = make_node(p[u]);
        segL[S_N + tinL[enc(u, 1)]] = make_node(p[u]);
    }
    for (int i = S_N - 1; i >= 1; --i) {
        segL[i] = merge_node(segL[2 * i], segL[2 * i + 1]);
    }

    auto update_segL = [&](int pos, long long w) {
        int idx = S_N + pos;
        segL[idx] = make_node(w);
        for (idx >>= 1; idx >= 1; idx >>= 1) {
            segL[idx] = merge_node(segL[2 * idx], segL[2 * idx + 1]);
        }
    };

    auto query_segL = [&](int l, int r) {
        SegNode resL = {0, 0, 0, true}, resR = {0, 0, 0, true};
        bool hasL = false, hasR = false;
        for (l += S_N, r += S_N + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) {
                resL = hasL ? merge_node(resL, segL[l]) : segL[l];
                hasL = true;
                ++l;
            }
            if (r & 1) {
                --r;
                resR = hasR ? merge_node(segL[r], resR) : segL[r];
                hasR = true;
            }
        }
        if (!hasL) return resR;
        if (!hasR) return resL;
        return merge_node(resL, resR);
    };

    auto query_path_L = [&](int top_u, int bot_u) {
        SegNode ans;
        bool has_ans = false;
        int u = bot_u;
        while (headL[u] != headL[top_u]) {
            SegNode cur = query_segL(tinL[headL[u]], tinL[u]);
            ans = has_ans ? merge_node(cur, ans) : cur;
            has_ans = true;
            u = parL[headL[u]];
        }
        SegNode cur = query_segL(tinL[top_u], tinL[u]);
        ans = has_ans ? merge_node(cur, ans) : cur;
        return ans;
    };

    for (int q = 0; q < m; ++q) {
        int type;
        cin >> type;
        if (type == 2) {
            int x;
            long long y;
            cin >> x >> y;
            p[x] = y;
            if (x >= 1 && x < n) {
                update_segL(tinL[enc(x, 0)], y);
                update_segL(tinL[enc(x, 1)], y);
            }
        } else {
            int l0, r0, k;
            cin >> l0 >> r0 >> k;
            if (k == 0 || l0 + 1 >= r0) {
                cout << 0 << '\n';
                continue;
            }
            SegNode total = make_node(p[l0]);
            if (k >= 2) {
                int i1 = rmqA.query(l0, r0);
                int j1 = rmqB.query(l0, r0);
                int l1 = min(i1, j1), r1 = max(i1, j1), typ1 = (i1 < j1 ? 0 : 1);
                if (l1 + 1 < r1) {
                    if (k == 2) {
                        total = merge_node(total, make_node(p[l1]));
                    } else {
                        int i2 = rmqA.query(l1, r1);
                        int j2 = rmqB.query(l1, r1);
                        int l2 = min(i2, j2), r2 = max(i2, j2);
                        if (l2 + 1 >= r2) {
                            total = merge_node(total, make_node(p[l1]));
                        } else if (k == 3) {
                            total = merge_node(total, make_node(p[l1]));
                            total = merge_node(total, make_node(p[l2]));
                        } else {
                            int i3 = rmqA.query(l2, r2);
                            int j3 = rmqB.query(l2, r2);
                            if (abs(i3 - j3) <= 1) {
                                total = merge_node(total, make_node(p[l1]));
                                total = merge_node(total, make_node(p[l2]));
                            } else {
                                int wend;
                                if (typ1 == 0) {
                                    if (i2 > j2) wend = w_end0[flip0_id[i2]];
                                    else if (i3 > j3) wend = w_end0[flip0_id[i3]];
                                    else {
                                        int delta = tLa.dep[i2] - tRb.dep[j2] + offset;
                                        int id = buckets0[delta].query(tLa.tin[i2], tLa.tout[i2], tRb.tin[j2], tRb.tout[j2]);
                                        wend = w_end0[id];
                                    }
                                } else {
                                    if (j2 > i2) wend = w_end1[flip1_id[j2]];
                                    else if (j3 > i3) wend = w_end1[flip1_id[j3]];
                                    else {
                                        int delta = tLb.dep[j2] - tRa.dep[i2] + offset;
                                        int id = buckets1[delta].query(tLb.tin[j2], tLb.tout[j2], tRa.tin[i2], tRa.tout[i2]);
                                        wend = w_end1[id];
                                    }
                                }
                                int start_u = enc(l1, typ1);
                                int L = depL[wend] - depL[start_u] + 1;
                                int m_steps = min(k - 1, L);
                                int bot_u = get_anc_L(wend, L - m_steps);
                                SegNode path_node = query_path_L(start_u, bot_u);
                                total = merge_node(total, path_node);
                            }
                        }
                    }
                }
            }
            cout << total.best << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (cin >> t) {
        while (t--) solve();
    }
    return 0;
}