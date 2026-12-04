#include <bits/stdc++.h>
using namespace std;

double binomProb(int n, int k, double p) {
    double c = 1.0;
    for (int i = 1; i <= k; i++) c = c * (n - k + i) / i;
    return c * pow(p, k) * pow(1.0 - p, n - k);
}

int main() {
    double pBoy = 1.09 / 2.09;
    double ans = 0.0;
    for (int boys = 3; boys <= 6; boys++) ans += binomProb(6, boys, pBoy);
    cout << fixed << setprecision(3) << ans << "\n";
    return 0;
}
