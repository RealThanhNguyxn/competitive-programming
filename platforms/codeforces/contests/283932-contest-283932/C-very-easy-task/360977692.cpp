#include <bits/stdc++.h>
using namespace std;

static inline bool can(long long t, long long n, long long x, long long y) {
    long long mn = min(x, y);
    if (t < mn) return false;
    t -= mn; // remaining time after first copy is ready
    long long copies = 1 + t / x + t / y;
    return copies >= n;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, x, y;
    cin >> n >> x >> y;

    long long lo = 0;
    long long hi = min(x, y) * n; // safe upper bound (<= 2e9)

    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (can(mid, n, x, y)) hi = mid;
        else lo = mid + 1;
    }

    cout << lo << "\n";
    return 0;
}
