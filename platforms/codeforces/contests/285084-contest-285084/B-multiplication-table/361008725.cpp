#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, k;
    cin >> n >> k;

    long long lo = 1, hi = n * n;

    auto count_le = [&](long long x) -> long long {
        long long cnt = 0;
        for (long long i = 1; i <= n; ++i) {
            cnt += min(n, x / i);
            if (cnt >= k) return cnt; // early stop tránh overflow/time
        }
        return cnt;
    };

    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (count_le(mid) >= k) hi = mid;
        else lo = mid + 1;
    }

    cout << lo << "\n";
    return 0;
}
