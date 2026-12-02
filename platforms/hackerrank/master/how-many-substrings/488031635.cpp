#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct FenwickRange {
    int n;
    vector<int64_t> b1, b2;

    explicit FenwickRange(int n) : n(n), b1(n + 2, 0), b2(n + 2, 0) {}

    void add_point(int idx, int64_t v) {
        int64_t v2 = v * (idx - 1);
        for (; idx <= n; idx += idx & -idx) {
            b1[idx] += v;
            b2[idx] += v2;
        }
    }

    void range_add(int l, int r, int64_t v) {
        if (l > r) return;
        add_point(l, v);
        add_point(r + 1, -v);
    }

    int64_t prefix_sum(int idx) const {
        int64_t s1 = 0, s2 = 0;
        for (int i = idx; i > 0; i -= i & -i) {
            s1 += b1[i];
            s2 += b2[i];
        }
        return s1 * idx - s2;
    }

    int64_t range_sum(int l, int r) const {
        return prefix_sum(r) - prefix_sum(l - 1);
    }
};

struct Solver {
    int n, sz = 1, last = 1;
    vector<array<int, 26>> nxt;
    vector<int> len, link, pos;

    // Link-Cut Tree arrays
    vector<array<int, 2>> ch;
    vector<int> fa, val, tag, stk;
    FenwickRange bit;

    explicit Solver(const string& s)
        : n(static_cast<int>(s.size())),
          nxt(2 * n + 2),
          len(2 * n + 2, 0),
          link(2 * n + 2, 0),
          pos(n + 1, 0),
          ch(2 * n + 2, {0, 0}),
          fa(2 * n + 2, 0),
          val(2 * n + 2, 0),
          tag(2 * n + 2, 0),
          stk(2 * n + 2, 0),
          bit(n) {
        for (int i = 1; i <= n; ++i) {
            extend(s[i - 1] - 'a', i);
        }
        for (int i = 1; i <= sz; ++i) {
            fa[i] = link[i];
        }
    }

    void extend(int c, int idx) {
        int cur = ++sz;
        len[cur] = len[last] + 1;
        int p = last;
        while (p && !nxt[p][c]) {
            nxt[p][c] = cur;
            p = link[p];
        }
        if (!p) {
            link[cur] = 1;
        } else {
            int q = nxt[p][c];
            if (len[p] + 1 == len[q]) {
                link[cur] = q;
            } else {
                int clone = ++sz;
                len[clone] = len[p] + 1;
                nxt[clone] = nxt[q];
                link[clone] = link[q];
                while (p && nxt[p][c] == q) {
                    nxt[p][c] = clone;
                    p = link[p];
                }
                link[q] = link[cur] = clone;
            }
        }
        last = cur;
        pos[idx] = cur;
    }

    bool is_root(int x) const {
        return ch[fa[x]][0] != x && ch[fa[x]][1] != x;
    }

    void apply(int x, int v) {
        val[x] = tag[x] = v;
    }

    void pushdown(int x) {
        if (tag[x]) {
            if (ch[x][0]) apply(ch[x][0], tag[x]);
            if (ch[x][1]) apply(ch[x][1], tag[x]);
            tag[x] = 0;
        }
    }

    void rotate(int x) {
        int y = fa[x], z = fa[y];
        int k = (ch[y][1] == x);
        if (!is_root(y)) ch[z][ch[z][1] == y] = x;
        fa[x] = z;
        ch[y][k] = ch[x][k ^ 1];
        if (ch[x][k ^ 1]) fa[ch[x][k ^ 1]] = y;
        ch[x][k ^ 1] = y;
        fa[y] = x;
    }

    void splay(int x) {
        int top = 0;
        stk[++top] = x;
        for (int u = x; !is_root(u); u = fa[u]) {
            stk[++top] = fa[u];
        }
        while (top) pushdown(stk[top--]);
        while (!is_root(x)) {
            int y = fa[x], z = fa[y];
            if (!is_root(y)) {
                rotate(((ch[y][1] == x) == (ch[z][1] == y)) ? y : x);
            }
            rotate(x);
        }
    }

    void advance(int r) {
        int x = pos[r], y = 0;
        for (int u = x; u; y = u, u = fa[u]) {
            splay(u);
            int e = val[u];
            int lo = len[fa[u]];
            int hi = len[u];
            if (e > 0 && hi > lo) {
                bit.range_add(e - hi + 1, e - lo, -1);
            }
            ch[u][1] = y;
        }
        apply(y, r);
        bit.range_add(1, r, 1);
    }

    int64_t query(int l, int r) const {
        return bit.range_sum(l, r);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    string s;
    cin >> s;

    vector<vector<pair<int, int>>> queries(n + 1);
    for (int i = 0; i < q; ++i) {
        int l, r;
        cin >> l >> r;
        queries[r + 1].emplace_back(l + 1, i);
    }

    Solver solver(s);
    vector<int64_t> ans(q);

    for (int r = 1; r <= n; ++r) {
        solver.advance(r);
        for (auto [l, idx] : queries[r]) {
            ans[idx] = solver.query(l, r);
        }
    }

    for (int i = 0; i < q; ++i) {
        cout << ans[i] << '\n';
    }
    return 0;
}
