#include <bits/stdc++.h>
using namespace std;

struct Op {
    char c;
    int x, l;
};

struct SegTree {
    int n;                      // number of leaves = coords.size() - 1
    vector<long long> blackLen;
    vector<int> blackSeg;
    vector<char> leftBlack, rightBlack;
    vector<int> lazy;           // -1 none, 0 set white, 1 set black
    vector<int> coords;

    SegTree(const vector<int>& xs) : coords(xs) {
        n = (int)coords.size() - 1;
        blackLen.assign(4 * max(1, n), 0);
        blackSeg.assign(4 * max(1, n), 0);
        leftBlack.assign(4 * max(1, n), 0);
        rightBlack.assign(4 * max(1, n), 0);
        lazy.assign(4 * max(1, n), -1);
    }

    long long segLength(int tl, int tr) {
        // node covers leaves [tl..tr], representing [coords[tl], coords[tr+1])
        return 1LL * coords[tr + 1] - coords[tl];
    }

    void apply_set(int v, int tl, int tr, int color) {
        lazy[v] = color;
        if (color == 1) {
            blackLen[v] = segLength(tl, tr);
            blackSeg[v] = 1;
            leftBlack[v] = rightBlack[v] = 1;
        } else {
            blackLen[v] = 0;
            blackSeg[v] = 0;
            leftBlack[v] = rightBlack[v] = 0;
        }
    }

    void push(int v, int tl, int tr) {
        if (lazy[v] == -1 || tl == tr) return;
        int tm = (tl + tr) >> 1;
        apply_set(v << 1, tl, tm, lazy[v]);
        apply_set(v << 1 | 1, tm + 1, tr, lazy[v]);
        lazy[v] = -1;
    }

    void pull(int v) {
        int lc = v << 1, rc = v << 1 | 1;
        blackLen[v] = blackLen[lc] + blackLen[rc];
        blackSeg[v] = blackSeg[lc] + blackSeg[rc] - (rightBlack[lc] && leftBlack[rc] ? 1 : 0);
        leftBlack[v] = leftBlack[lc];
        rightBlack[v] = rightBlack[rc];
    }

    void update(int v, int tl, int tr, int l, int r, int color) {
        if (l > tr || r < tl) return;
        if (l <= tl && tr <= r) {
            apply_set(v, tl, tr, color);
            return;
        }
        push(v, tl, tr);
        int tm = (tl + tr) >> 1;
        update(v << 1, tl, tm, l, r, color);
        update(v << 1 | 1, tm + 1, tr, l, r, color);
        pull(v);
    }

    void update(int l, int r, int color) {
        // update leaves [l..r] inclusive
        if (n <= 0 || l > r) return;
        update(1, 0, n - 1, l, r, color);
    }

    int getBlackSeg() const { return n <= 0 ? 0 : blackSeg[1]; }
    long long getBlackLen() const { return n <= 0 ? 0 : blackLen[1]; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    vector<Op> ops(q);
    vector<int> all;
    all.reserve(2 * q);

    for (int i = 0; i < q; i++) {
        cin >> ops[i].c >> ops[i].x >> ops[i].l;
        int x = ops[i].x;
        int y = ops[i].x + ops[i].l;
        all.push_back(x);
        all.push_back(y);
    }

    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());

    SegTree st(all);

    for (int i = 0; i < q; i++) {
        int x = ops[i].x;
        int y = ops[i].x + ops[i].l;

        int L = (int)(lower_bound(all.begin(), all.end(), x) - all.begin());
        int R = (int)(lower_bound(all.begin(), all.end(), y) - all.begin());
        // affected leaves are [L .. R-1]
        int color = (ops[i].c == 'B') ? 1 : 0;
        st.update(L, R - 1, color);

        cout << st.getBlackSeg() << " " << st.getBlackLen() << "\n";
    }
    return 0;
}
