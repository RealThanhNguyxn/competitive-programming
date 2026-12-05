#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    double c;
    cin >> c;

    double lo = 0.0;
    double hi = max(1.0, sqrt(c) + 1.0);

    for (int it = 0; it < 100; ++it) {
        double mid = (lo + hi) / 2.0;
        double val = mid * mid + sqrt(mid);
        if (val < c) lo = mid;
        else hi = mid;
    }

    cout << fixed << setprecision(15) << hi << "\n";
    return 0;
}
