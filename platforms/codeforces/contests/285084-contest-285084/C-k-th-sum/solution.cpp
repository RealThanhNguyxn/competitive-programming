#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;

    vector<long long> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    long long lo = a[0] + b[0];
    long long hi = a[n - 1] + b[n - 1];

    auto count_le = [&](long long x) -> long long {
        long long cnt = 0;
        int j = n - 1;
        for (int i = 0; i < n; ++i) {
            while (j >= 0 && a[i] + b[j] > x) --j;
            cnt += (j + 1);
            if (j < 0) break; // thêm 0 cho các i còn lại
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
