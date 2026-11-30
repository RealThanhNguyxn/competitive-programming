#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    long long lo = 0, hi = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        lo = max(lo, a[i]);
        hi += a[i];
    }

    auto can = [&](long long X) -> bool {
        int parts = 1;
        long long cur = 0;
        for (int i = 0; i < n; ++i) {
            if (cur + a[i] <= X) cur += a[i];
            else {
                ++parts;
                cur = a[i];
                if (parts > k) return false;
            }
        }
        return true;
    };

    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (can(mid)) hi = mid;
        else lo = mid + 1;
    }

    cout << lo << "\n";
    return 0;
}
