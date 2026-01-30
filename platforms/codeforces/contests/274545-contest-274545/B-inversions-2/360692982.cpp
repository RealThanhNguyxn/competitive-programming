#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n = 0) { init(n); }
    void init(int n_) {
        n = n_;
        bit.assign(n + 1, 0);
    }
    void add(int i, int v) { // 1-indexed
        for (; i <= n; i += i & -i) bit[i] += v;
    }
    int sumPrefix(int i) const { // 1..i
        int s = 0;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    // smallest idx such that sumPrefix(idx) >= k (k >= 1)
    int kth(int k) const {
        int idx = 0;
        int pw = 1;
        while ((pw << 1) <= n) pw <<= 1;
        for (int d = pw; d > 0; d >>= 1) {
            int nxt = idx + d;
            if (nxt <= n && bit[nxt] < k) {
                idx = nxt;
                k -= bit[nxt];
            }
        }
        return idx + 1;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    // r[i] = rank of p[i] among first i elements (1..i)
    vector<int> r(n + 1);
    for (int i = 1; i <= n; i++) r[i] = i - a[i];

    // Build order of indices by increasing value: L[1..n] (slot -> original index)
    Fenwick fw(n);
    for (int i = 1; i <= n; i++) fw.add(i, 1);

    vector<int> L(n + 1, 0);
    for (int i = n; i >= 1; i--) {
        int pos = fw.kth(r[i]);   // place index i into r[i]-th free slot
        L[pos] = i;
        fw.add(pos, -1);
    }

    // Assign values: slot = value, goes to original index L[slot]
    vector<int> p(n + 1, 0);
    for (int val = 1; val <= n; val++) {
        int idx = L[val];
        p[idx] = val;
    }

    for (int i = 1; i <= n; i++) {
        cout << p[i] << (i == n ? '\n' : ' ');
    }
    return 0;
}
