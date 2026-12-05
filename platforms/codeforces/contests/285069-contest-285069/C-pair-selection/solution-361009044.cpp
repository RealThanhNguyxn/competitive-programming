#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> a(n), b(n);
    double hi = 0.0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> b[i];
        hi = max(hi, (double)a[i] / (double)b[i]);
    }

    vector<double> v(n);

    auto ok = [&](double R) -> bool {
        for (int i = 0; i < n; ++i) v[i] = (double)a[i] - R * (double)b[i];
        nth_element(v.begin(), v.begin() + k, v.end(), greater<double>());
        double sum = 0.0;
        for (int i = 0; i < k; ++i) sum += v[i];
        return sum >= 0.0;
    };

    double lo = 0.0;
    for (int it = 0; it < 70; ++it) {
        double mid = (lo + hi) / 2.0;
        if (ok(mid)) lo = mid;
        else hi = mid;
    }

    cout.setf(std::ios::fixed);
    cout << setprecision(10) << lo << "\n";
    return 0;
}
