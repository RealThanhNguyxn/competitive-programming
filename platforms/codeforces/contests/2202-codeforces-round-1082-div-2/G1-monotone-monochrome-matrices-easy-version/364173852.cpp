#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;

    Fenwick() : n(0) {}
    explicit Fenwick(int n_) { init(n_); }

    void init(int n_) {
        n = n_;
        bit.assign(n + 1, 0);
    }

    void add(int idx, int val) {
        for (; idx <= n; idx += idx & -idx) bit[idx] += val;
    }

    int sumPrefix(int idx) const {
        int res = 0;
        for (; idx > 0; idx -= idx & -idx) res += bit[idx];
        return res;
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

        vector<int> rowDeg(n + 1, 0), colDeg(n + 1, 0);

        // Fenwick over row degrees: degree d is stored at index d+1 (1..n+1)
        Fenwick fw(n + 1);
        fw.add(1, n); // initially all n rows have degree 0

        vector<int> diff(n + 1, 0); // diff[1..n] = a[k] - b[k]
        int bad = 0;                // number of k with diff[k] != 0

        auto addDiff = [&](int k, int delta) {
            if (k < 1 || k > n) return;
            if (diff[k] == 0) ++bad;
            diff[k] += delta;
            if (diff[k] == 0) --bad;
        };

        while (q--) {
            int r, c;
            cin >> r >> c;

            // --- Update row side: a[pos] += 1 ---
            int oldR = rowDeg[r];

            // #rows with degree > oldR
            int cntLE = fw.sumPrefix(oldR + 1); // degrees <= oldR
            int cntGreater = n - cntLE;
            int pos = cntGreater + 1;           // 1-indexed in sorted degrees

            addDiff(pos, +1);

            // move this row from degree oldR to oldR+1
            fw.add(oldR + 1, -1);
            fw.add(oldR + 2, +1);
            rowDeg[r]++;

            // --- Update column side: b[oldC+1] += 1 ---
            int oldC = colDeg[c];
            addDiff(oldC + 1, -1); // diff = a - b, so b++ => diff--
            colDeg[c]++;

            cout << (bad == 0 ? "YES" : "NO") << '\n';
        }
    }

    return 0;
}