#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k, n;
    cin >> k >> n;
    vector<long long> a(n);
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
    }

    auto ok = [&](long long x) -> bool {
        long long total = 0;
        for (int i = 0; i < n; i++) total += min(a[i], x);
        return total >= (long long)k * x;
    };

    long long lo = 0, hi = sum / k + 1; // hi is infeasible upper bound (exclusive)
    while (lo + 1 < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (ok(mid)) lo = mid;
        else hi = mid;
    }

    cout << lo << "\n";
    return 0;
}
