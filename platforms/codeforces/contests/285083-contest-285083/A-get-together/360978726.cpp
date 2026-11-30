#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long double> x(n), v(n);
    for (int i = 0; i < n; i++) {
        long long xi, vi;
        cin >> xi >> vi;
        x[i] = (long double)xi;
        v[i] = (long double)vi;
    }

    auto can = [&](long double T) -> bool {
        long double L = -1e30L, R = 1e30L;
        for (int i = 0; i < n; i++) {
            L = max(L, x[i] - v[i] * T);
            R = min(R, x[i] + v[i] * T);
        }
        return L <= R;
    };

    long double lo = 0.0L, hi = 2e9L; // đủ vì xi trong [-1e9,1e9], v>=1 => T <= 2e9
    for (int it = 0; it < 100; it++) {
        long double mid = (lo + hi) / 2.0L;
        if (can(mid)) hi = mid;
        else lo = mid;
    }

    cout << fixed << setprecision(10) << (double)hi << "\n";
    return 0;
}
