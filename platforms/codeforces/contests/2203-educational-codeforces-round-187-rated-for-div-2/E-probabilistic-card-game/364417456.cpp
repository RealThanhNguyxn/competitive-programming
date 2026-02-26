#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 998244353;

struct FenwickLL {
    int n;
    vector<long long> bit;
    FenwickLL(int n=0): n(n), bit(n+1, 0) {}
    void add(int i, long long v){
        for(; i<=n; i+=i&-i) bit[i] += v;
    }
    long long sumPrefix(int i) const {
        long long r = 0;
        for(; i>0; i-=i&-i) r += bit[i];
        return r;
    }
};

struct FenwickInt {
    int n;
    vector<int> bit;
    FenwickInt(int n=0): n(n), bit(n+1, 0) {}
    void add(int i, int v){
        for(; i<=n; i+=i&-i) bit[i] += v;
    }
    int sumPrefix(int i) const {
        int r = 0;
        for(; i>0; i-=i&-i) r += bit[i];
        return r;
    }
    int kth(int k) const {
        int idx = 0;
        int bitMask = 1;
        while ((bitMask << 1) <= n) bitMask <<= 1;
        for (int step = bitMask; step; step >>= 1) {
            int nxt = idx + step;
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

    int m;
    cin >> m;
    vector<long long> a(m);
    for (int i = 0; i < m; i++) cin >> a[i];

    vector<long long> coord = a;
    sort(coord.begin(), coord.end());
    coord.erase(unique(coord.begin(), coord.end()), coord.end());
    int M = (int)coord.size();

    vector<long long> xs(M + 1);
    for (int i = 1; i <= M; i++) xs[i] = coord[i - 1];

    FenwickInt bitC(M);
    FenwickLL bitS(M);

    vector<long long> inv(m + 1, 0);
    inv[1] = 1;
    for (int i = 2; i <= m; i++) {
        inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
    }

    auto getByRank = [&](int r) -> pair<long long,long long> {
        int pos = bitC.kth(r);
        long long x = xs[pos];
        long long sum = bitS.sumPrefix(pos);
        return {x, sum};
    };

    auto computeL = [&](int k, int n, long long totalSum) -> long long {
        if (k <= 1) return 0;
        int r = k - 1;
        auto [x, sumr] = getByRank(r);
        return 1LL * r * x - sumr;
    };

    auto computeR = [&](int k, int n, long long totalSum) -> long long {
        if (k >= n) return 0;
        int r = k + 1;
        auto [x, sumr] = getByRank(r);
        return (totalSum - sumr) - 1LL * (n - r) * x;
    };

    auto F = [&](int k, int n, long long totalSum) -> long long {
        long long L = computeL(k, n, totalSum);
        long long R = computeR(k, n, totalSum);
        return max(L, R);
    };

    bool firstOut = true;
    for (int i = 1; i <= m; i++) {
        long long val = a[i - 1];
        int idx = (int)(lower_bound(coord.begin(), coord.end(), val) - coord.begin()) + 1;
        bitC.add(idx, 1);
        bitS.add(idx, val);

        if (i < 3) continue;

        int n = i;
        int denom = n - 2;
        long long totalSum = bitS.sumPrefix(M);

        int lo = 1, hi = n, cross = n + 1;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            long long L = computeL(mid, n, totalSum);
            long long R = computeR(mid, n, totalSum);
            if (L >= R) {
                cross = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        int k = cross;
        if (k > n) k = n;

        long long bestNum = F(k, n, totalSum);
        if (k > 1) bestNum = min(bestNum, F(k - 1, n, totalSum));

        long long ans = (bestNum % MOD) * inv[denom] % MOD;

        if (!firstOut) cout << ' ';
        firstOut = false;
        cout << ans;
    }
    cout << '\n';
    return 0;
}