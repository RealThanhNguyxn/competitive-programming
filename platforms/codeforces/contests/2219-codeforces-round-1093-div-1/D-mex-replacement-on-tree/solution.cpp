#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick() {}
    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void add(int idx, long long val) {
        for (idx++; idx <= n; idx += idx & -idx) bit[idx] += val;
    }

    long long sumPrefix(int r) const { // [0, r)
        long long res = 0;
        for (; r > 0; r -= r & -r) res += bit[r];
        return res;
    }

    long long rangeSum(int l, int r) const { // [l, r)
        return sumPrefix(r) - sumPrefix(l);
    }
};

struct FirstAbsentSeg {
    int n;
    vector<int> seg;

    FirstAbsentSeg() {}
    FirstAbsentSeg(int m) { init(m); }

    void init(int m) {
        n = 1;
        while (n < m) n <<= 1;
        seg.assign(2 * n, 0);
        for (int i = 0; i < m; i++) seg[n + i] = 1; // absent initially
        for (int i = n - 1; i >= 1; i--) seg[i] = seg[i << 1] + seg[i << 1 | 1];
    }

    void setPoint(int pos, int val) {
        int p = pos + n;
        seg[p] = val;
        for (p >>= 1; p >= 1; p >>= 1) {
            seg[p] = seg[p << 1] + seg[p << 1 | 1];
        }
    }

    int firstOne(int l) const {
        return firstOne(1, 0, n, l);
    }

    int firstOne(int idx, int nl, int nr, int l) const {
        if (nr <= l || seg[idx] == 0) return -1;
        if (nr - nl == 1) return nl;
        int mid = (nl + nr) >> 1;
        int left = firstOne(idx << 1, nl, mid, l);
        if (left != -1) return left;
        return firstOne(idx << 1 | 1, mid, nr, l);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        vector<int> p(n);
        for (int i = 0; i < n; i++) cin >> p[i];

        vector<vector<int>> g(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            --u; --v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        // Euler tour + mex1 / mex2
        vector<int> tin(n), tout(n), mex1(n), mex2(n);
        FirstAbsentSeg pathSeg(n + 2);

        int timer = 0;
        vector<array<int, 3>> st;
        st.push_back({0, -1, 0}); // {v, parent, state}, 0=enter, 1=exit

        while (!st.empty()) {
            auto [v, par, state] = st.back();
            st.pop_back();

            if (state == 0) {
                pathSeg.setPoint(p[v], 0); // present on current root->v path
                tin[v] = timer++;

                mex1[v] = pathSeg.firstOne(0);
                mex2[v] = pathSeg.firstOne(mex1[v] + 1);

                st.push_back({v, par, 1});
                for (int i = (int)g[v].size() - 1; i >= 0; i--) {
                    int to = g[v][i];
                    if (to == par) continue;
                    st.push_back({to, v, 0});
                }
            } else {
                tout[v] = timer;
                pathSeg.setPoint(p[v], 1); // remove from current path
            }
        }

        long long base = 0;
        for (int v = 0; v < n; v++) base += mex1[v];

        vector<vector<int>> byMex(n + 1);
        for (int v = 0; v < n; v++) byMex[mex1[v]].push_back(v);

        vector<int> posOfValue(n);
        for (int v = 0; v < n; v++) posOfValue[p[v]] = v;

        vector<long long> gain(n, 0);

        // Negative part:
        // sum_{u in subtree(v), mex1[u] >= p[v]} (p[v] - mex1[u])
        {
            Fenwick cntBit(n), sumBit(n);

            // mex1 can be n, and those should already be active for every a in [0..n-1]
            for (int u : byMex[n]) {
                cntBit.add(tin[u], 1);
                sumBit.add(tin[u], mex1[u]);
            }

            for (int a = n - 1; a >= 0; a--) {
                for (int u : byMex[a]) {
                    cntBit.add(tin[u], 1);
                    sumBit.add(tin[u], mex1[u]);
                }

                int v = posOfValue[a];
                long long cnt = cntBit.rangeSum(tin[v], tout[v]);
                long long sum = sumBit.rangeSum(tin[v], tout[v]);
                gain[v] += 1LL * a * cnt - sum;
            }
        }

        long long bestGain = 0;

        // Positive part, grouped by mex1 = m
        {
            Fenwick valBit(n), changedCntBit(n);
            vector<long long> curVal(n, 0);
            vector<int> changed(n, 0);

            for (int m = 0; m <= n; m++) {
                auto grp = byMex[m];
                if (grp.empty()) continue;

                // Initially each u contributes mex2[u] - m
                for (int u : grp) {
                    curVal[tin[u]] = mex2[u] - m;
                    valBit.add(tin[u], curVal[tin[u]]);
                }

                vector<int> ordMex2 = grp, ordP = grp;
                sort(ordMex2.begin(), ordMex2.end(),
                     [&](int x, int y) { return mex2[x] < mex2[y]; });
                sort(ordP.begin(), ordP.end(),
                     [&](int x, int y) { return p[x] > p[y]; });

                int ptr = (int)ordMex2.size() - 1;

                for (int v : ordP) {
                    int a = p[v];

                    // Vertices with mex2 > a switch from (mex2-m) to (-m),
                    // because min(a, mex2) - m becomes a - m.
                    while (ptr >= 0 && mex2[ordMex2[ptr]] > a) {
                        int u = ordMex2[ptr--];
                        int pos = tin[u];

                        valBit.add(pos, -m - curVal[pos]);
                        curVal[pos] = -m;

                        if (!changed[pos]) {
                            changed[pos] = 1;
                            changedCntBit.add(pos, 1);
                        }
                    }

                    if (a > m) {
                        gain[v] += valBit.rangeSum(tin[v], tout[v])
                                 + 1LL * a * changedCntBit.rangeSum(tin[v], tout[v]);
                        bestGain = max(bestGain, gain[v]);
                    }
                }

                // cleanup this group
                for (int u : grp) {
                    int pos = tin[u];
                    valBit.add(pos, -curVal[pos]);
                    curVal[pos] = 0;
                    if (changed[pos]) {
                        changed[pos] = 0;
                        changedCntBit.add(pos, -1);
                    }
                }
            }
        }

        cout << base + bestGain << '\n';
    }

    return 0;
}