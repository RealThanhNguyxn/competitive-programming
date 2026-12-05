#include <bits/stdc++.h>
using namespace std;

static inline bool ok(long long s, long long w, long long h, long long n) {
    long long a = s / w;
    long long b = s / h;
    if (a == 0 || b == 0) return false;
    // a*b >= n  <=>  a >= ceil(n/b)
    long long need = (n + b - 1) / b;
    return a >= need;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long w, h, n;
    cin >> w >> h >> n;

    long long lo = 0;
    long long hi = max(w, h);
    while (!ok(hi, w, h, n)) {
        hi *= 2;
    }

    while (lo + 1 < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (ok(mid, w, h, n)) hi = mid;
        else lo = mid;
    }

    cout << hi << "\n";
    return 0;
}
