#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> x(n);
    for (int i = 0; i < n; ++i) cin >> x[i];

    auto can = [&](long long d) -> bool {
        int cnt = 1;
        long long last = x[0];
        for (int i = 1; i < n; ++i) {
            if (x[i] - last >= d) {
                ++cnt;
                last = x[i];
                if (cnt >= k) return true;
            }
        }
        return cnt >= k;
    };

    long long lo = 0, hi = x.back() - x.front(); // hi khả thi tối đa
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2; // upper mid
        if (can(mid)) lo = mid;
        else hi = mid - 1;
    }

    cout << lo << "\n";
    return 0;
}
