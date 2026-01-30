#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n = 0) { init(n); }
    void init(int n_) { n = n_; bit.assign(n + 1, 0); }
    void add(int i, int v) { // 1-indexed
        for (; i <= n; i += i & -i) bit[i] += v;
    }
    int sum(int i) const { // 1..i
        int s = 0;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
};

struct Seg { int l, r, id; };
struct Qry { int t, r, id, which; }; // which: 0->A, 1->B

// count for each segment i: #segments y with l_i < l_y < r_i < r_y
static vector<long long> count_type1(int nSeg, int Npos, const vector<int>& L, const vector<int>& R) {
    vector<Seg> segs;
    segs.reserve(nSeg);
    for (int i = 1; i <= nSeg; i++) segs.push_back({L[i], R[i], i});
    sort(segs.begin(), segs.end(), [](const Seg& a, const Seg& b){ return a.l < b.l; });

    vector<Qry> qs;
    qs.reserve(2 * nSeg);
    for (int i = 1; i <= nSeg; i++) {
        qs.push_back({R[i], R[i], i, 0});      // A: add segments with l < r_i
        qs.push_back({L[i] + 1, R[i], i, 1});  // B: add segments with l <= l_i
    }
    sort(qs.begin(), qs.end(), [](const Qry& a, const Qry& b){ return a.t < b.t; });

    Fenwick fw(Npos);
    int ptr = 0;
    int tot = 0;
    vector<long long> A(nSeg + 1, 0), B(nSeg + 1, 0);

    for (auto &q : qs) {
        while (ptr < nSeg && segs[ptr].l < q.t) {
            fw.add(segs[ptr].r, 1);
            tot++;
            ptr++;
        }
        long long suffix = (long long)tot - fw.sum(q.r); // count of r > q.r
        if (q.which == 0) A[q.id] = suffix;
        else B[q.id] = suffix;
    }

    vector<long long> res(nSeg + 1, 0);
    for (int i = 1; i <= nSeg; i++) res[i] = A[i] - B[i];
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int Npos = 2 * n;

    vector<int> first(n + 1, -1), L(n + 1), R(n + 1);
    for (int pos = 1; pos <= Npos; pos++) {
        int x; cin >> x;
        if (first[x] == -1) first[x] = pos;
        else {
            L[x] = first[x];
            R[x] = pos;
        }
    }

    // type1 in original: l_i < l_y < r_i < r_y
    auto c1 = count_type1(n, Npos, L, R);

    // type2 in original corresponds to type1 in reversed positions
    vector<int> L2(n + 1), R2(n + 1);
    for (int i = 1; i <= n; i++) {
        L2[i] = (Npos + 1) - R[i];
        R2[i] = (Npos + 1) - L[i];
    }
    auto c2 = count_type1(n, Npos, L2, R2);

    for (int i = 1; i <= n; i++) {
        cout << (c1[i] + c2[i]) << (i == n ? '\n' : ' ');
    }
    return 0;
}
