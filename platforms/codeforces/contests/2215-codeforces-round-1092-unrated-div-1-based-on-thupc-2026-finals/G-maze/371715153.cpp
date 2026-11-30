#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y;
};

struct SegmentNode {
    int line;
    int l, r;
};

struct Forest {
    int n;
    vector<Point> baseObs;

    vector<SegmentNode> seg;          // 1-indexed
    vector<vector<int>> lines;        // line -> segment ids on that line
    vector<vector<int>> g;            // forest edges
    vector<int> depth;
    vector<array<int, 20>> up;

    static constexpr int LOG = 20;
    int cnt = 0;

    Forest() {}
    Forest(int n_, const vector<Point>& obs) : n(n_), baseObs(obs) {}

    static bool cmpPoint(const Point& a, const Point& b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    }

    void add_segment(int line, int l, int r) {
        if (l > r) return;
        ++cnt;
        seg[cnt] = {line, l, r};
        lines[line].push_back(cnt);
    }

    void dfs(int u, int p) {
        depth[u] = depth[p] + 1;
        up[u][0] = p;
        for (int i = 1; i < LOG; ++i) {
            up[u][i] = up[up[u][i - 1]][i - 1];
        }
        for (int v : g[u]) {
            if (v == p) continue;
            dfs(v, u);
        }
    }

    int lca(int a, int b) const {
        if (a == 0 || b == 0) return 0;
        int x = a, y = b;
        if (depth[x] < depth[y]) swap(x, y);

        int diff = depth[x] - depth[y];
        for (int i = LOG - 1; i >= 0; --i) {
            if ((diff >> i) & 1) x = up[x][i];
        }
        if (x == y) return x;

        for (int i = LOG - 1; i >= 0; --i) {
            if (up[x][i] != up[y][i]) {
                x = up[x][i];
                y = up[y][i];
            }
        }
        return up[x][0];
    }

    int tree_dist(int a, int b) const {
        int c = lca(a, b);
        if (c == 0) return -1;
        return depth[a] + depth[b] - 2 * depth[c];
    }

    void build_type0(const vector<Point>& obs, bool diagonal) {
        // diagonal = false : lines are x in [1..n], coord is y
        // diagonal = true  : lines are x+y in [2..2n], coord is x-y
        vector<Point> p = obs;
        if (diagonal) {
            for (auto& pt : p) {
                int x = pt.x, y = pt.y;
                pt.x = x + y;
                pt.y = x - y;
            }
        }
        sort(p.begin(), p.end(), cmpPoint);

        int lineL = diagonal ? 2 : 1;
        int lineR = diagonal ? 2 * n : n;
        lines.assign(lineR + 2, {});

        int ptr = 0;
        int m = (int)p.size();

        for (int line = lineL; line <= lineR; ++line) {
            int low = diagonal ? -min(line - 2, 2 * n - line) : 1;
            int high = diagonal ?  min(line - 2, 2 * n - line) : n;

            while (ptr < m && p[ptr].x < line) ++ptr;
            int j = ptr;

            int curL = low;
            while (j < m && p[j].x == line) {
                if (p[j].y == curL) {
                    ++curL;
                } else if (p[j].y > curL) {
                    add_segment(line, curL, p[j].y - 1);
                    curL = p[j].y + 1;
                }
                ++j;
            }
            add_segment(line, curL, high);
            ptr = j;
        }

        // connect neighboring lines
        for (int line = lineL; line < lineR; ++line) {
            auto& A = lines[line];
            auto& B = lines[line + 1];
            int j = 0;

            for (int idA : A) {
                int L = seg[idA].l;
                int R = seg[idA].r;

                // For x / y projections, moving to adjacent line allows coord change -1/0/+1.
                // For diagonal projections, only exact overlap matters.
                while (j < (int)B.size() && seg[B[j]].r < L - (!diagonal)) ++j;

                bool advanced = false;
                while (j < (int)B.size() && seg[B[j]].l <= R + (!diagonal)) {
                    int idB = B[j];
                    g[idA].push_back(idB);
                    g[idB].push_back(idA);
                    ++j;
                    advanced = true;
                }
                if (advanced) --j;
            }
        }
    }

    void build(int type) {
        int maxNodes = (int)baseObs.size() + 4 * n + 5;
        seg.assign(maxNodes, {});
        g.assign(maxNodes, {});
        depth.assign(maxNodes, 0);
        up.assign(maxNodes, {});
        cnt = 0;

        if (type == 0) {
            build_type0(baseObs, false);
        } else if (type == 1) {
            vector<Point> obs = baseObs;
            for (auto& pt : obs) swap(pt.x, pt.y);
            build_type0(obs, false);
        } else if (type == 2) {
            build_type0(baseObs, true);
        } else {
            vector<Point> obs = baseObs;
            for (auto& pt : obs) pt.y = n + 1 - pt.y;
            build_type0(obs, true);
        }

        for (int i = 1; i <= cnt; ++i) {
            if (!depth[i]) dfs(i, 0);
        }

        seg.resize(cnt + 1);
        g.resize(cnt + 1);
        depth.resize(cnt + 1);
        up.resize(cnt + 1);
    }

    int locate_on_type0(int line, int coord) const {
        if (line < 0 || line >= (int)lines.size()) return 0;
        const auto& v = lines[line];

        int lo = 0, hi = (int)v.size() - 1;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            int id = v[mid];
            if (seg[id].r < coord) lo = mid + 1;
            else hi = mid - 1;
        }
        if (lo < (int)v.size()) {
            int id = v[lo];
            if (seg[id].l <= coord && coord <= seg[id].r) return id;
        }
        return 0;
    }

    int query(int type, int sx, int sy, int tx, int ty) const {
        if (type == 0) {
            int a = locate_on_type0(sx, sy);
            int b = locate_on_type0(tx, ty);
            if (!a || !b) return -1;
            return tree_dist(a, b);
        }
        if (type == 1) return query(0, sy, sx, ty, tx);
        if (type == 2) return query(0, sx + sy, sx - sy, tx + ty, tx - ty);
        return query(2, sx, n + 1 - sy, tx, n + 1 - ty);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<Point> obs(m);
    for (int i = 0; i < m; ++i) {
        cin >> obs[i].x >> obs[i].y;
    }

    array<Forest, 4> forest;
    for (int t = 0; t < 4; ++t) {
        forest[t] = Forest(n, obs);
        forest[t].build(t);
    }

    while (q--) {
        int sx, sy, tx, ty;
        cin >> sx >> sy >> tx >> ty;

        int dx = forest[0].query(0, sx, sy, tx, ty);
        if (dx == -1) {
            cout << -1 << '\n';
            continue;
        }

        int dy  = forest[1].query(1, sx, sy, tx, ty);
        int d1  = forest[2].query(2, sx, sy, tx, ty);
        int d2  = forest[3].query(3, sx, sy, tx, ty);

        long long ans = (2LL * dx + 2LL * dy + d1 + d2) / 2;
        cout << ans << '\n';
    }

    return 0;
}