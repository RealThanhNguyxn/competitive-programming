#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int64 solveQuery(int64 n, int64 k) {
    if (n <= 1) return 0;
    int64 limit = n * k;
    int64 m = n / 2;
    // f(i) = i * (n - i) is increasing on [1, m]; find the largest i0 <= m with f(i0) <= limit.
    int64 lo = 0, hi = m;
    while (lo < hi) {
        int64 mid = lo + (hi - lo + 1) / 2;
        if (mid * (n - mid) <= limit) lo = mid;
        else hi = mid - 1;
    }
    if (lo == m) return n - 1;
    return 2 * lo;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    if (!(cin >> q)) return 0;
    while (q--) {
        int64 n, k;
        cin >> n >> k;
        cout << solveQuery(n, k) << "\n";
    }
    return 0;
}
