#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n;
    vector<long long> f;
    BIT(int n=0) { init(n); }
    void init(int n_) { n = n_; f.assign(n + 1, 0); }
    void add(int i, long long v) {
        for (; i <= n; i += i & -i) f[i] += v;
    }
    long long sum(int i) const {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += f[i];
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    BIT bitD(n + 2), bitC(n + 2); // +2 to safely update r+1

    while (m--) {
        int t;
        cin >> t;
        if (t == 1) {
            int l, r;
            long long a, d;
            cin >> l >> r >> a >> d; // 1-indexed
            long long D = d;
            long long C = a - d * 1LL * l;

            bitD.add(l, D);
            if (r + 1 <= bitD.n) bitD.add(r + 1, -D);

            bitC.add(l, C);
            if (r + 1 <= bitC.n) bitC.add(r + 1, -C);
        } else {
            int p;
            cin >> p;
            long long Dsum = bitD.sum(p);
            long long Csum = bitC.sum(p);
            cout << Dsum * 1LL * p + Csum << "\n";
        }
    }
    return 0;
}
