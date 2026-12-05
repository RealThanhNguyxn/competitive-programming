#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n;
    vector<int> t;
    void init(int n_) {
        n = n_;
        t.assign(n + 2, 0);
    }
    void update(int i) {
        for (++i; i <= n + 1; i += i & -i) t[i] += 1;
    }
    int query(int i) {
        int s = 0;
        for (++i; i > 0; i -= i & -i) s += t[i];
        return s;
    }
    int query(int l, int r) {
        if (l > r) return 0;
        return query(r) - (l > 0 ? query(l - 1) : 0);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<long long> a(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];

        // S[i] = a[1] - a[2] + a[3] - ... + (-1)^(i+1) * a[i], S[0] = 0
        vector<long long> S(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            S[i] = S[i - 1] + ((i & 1) ? a[i] : -a[i]);
        }

        // Coordinate compression
        vector<long long> vals(S.begin(), S.end());
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int m = (int)vals.size();
        auto idx = [&](long long x) {
            return int(lower_bound(vals.begin(), vals.end(), x) - vals.begin());
        };

        BIT bitEven, bitOdd;
        bitEven.init(m);
        bitOdd.init(m);

        long long ans = 0;
        // For v in [0..n] play role of "v" = r; we previously inserted u < v.
        // Pair (u = l-1, v = r): l odd, r odd => u even, v odd, S[v] > S[u].
        //                       l even, r even => u odd, v even, S[v] < S[u].
        for (int v = 0; v <= n; v++) {
            int p = idx(S[v]);
            if (v & 1) {
                // v odd: count even u < v with S[u] < S[v]
                ans += bitEven.query(0, p - 1);
            } else {
                // v even: count odd u < v with S[u] > S[v]
                ans += bitOdd.query(p + 1, m - 1);
            }
            if (v & 1) bitOdd.update(p);
            else bitEven.update(p);
        }

        cout << ans << '\n';
    }
    return 0;
}
