#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<double> a(n);
    double hi = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        hi = max(hi, a[i]);
    }

    double lo = 0.0;
    for (int it = 0; it < 80; it++) {
        double mid = (lo + hi) / 2.0;
        if (mid == 0.0) { lo = mid; continue; }

        long long pieces = 0;
        for (double x : a) {
            pieces += (long long)(x / mid);
            if (pieces >= k) break;
        }
        if (pieces >= k) lo = mid;
        else hi = mid;
    }

    cout.setf(std::ios::fixed);
    cout << setprecision(10) << lo << "\n";
    return 0;
}
