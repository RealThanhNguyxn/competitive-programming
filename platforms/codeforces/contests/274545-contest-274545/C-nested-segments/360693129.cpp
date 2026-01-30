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
    int sumPrefix(int i) const { // 1..i
        int s = 0;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
};

struct Seg {
    int l, r, id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int N = 2 * n;

    vector<int> first(n + 1, -1), l(n + 1), r(n + 1);
    for (int pos = 1; pos <= N; pos++) {
        int x; cin >> x;
        if (first[x] == -1) first[x] = pos;
        else {
            l[x] = first[x];
            r[x] = pos;
        }
    }

    vector<Seg> segs;
    segs.reserve(n);
    for (int i = 1; i <= n; i++) segs.push_back({l[i], r[i], i});

    sort(segs.begin(), segs.end(), [](const Seg& a, const Seg& b) {
        return a.l < b.l;
    });

    Fenwick fw(N);
    vector<int> ans(n + 1, 0);

    // process from larger l to smaller l
    for (int i = n - 1; i >= 0; i--) {
        int ridx = segs[i].r;
        ans[segs[i].id] = fw.sumPrefix(ridx - 1); // count r < r_i
        fw.add(ridx, 1);
    }

    for (int i = 1; i <= n; i++) {
        cout << ans[i] << (i == n ? '\n' : ' ');
    }
    return 0;
}
