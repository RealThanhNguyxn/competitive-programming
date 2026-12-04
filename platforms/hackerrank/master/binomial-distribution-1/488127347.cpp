#include <bits/stdc++.h>
using namespace std;

double binomProb(int n, int k, double p) {
    double c = 1.0;
    for (int i = 1; i <= k; i++) c = c * (n - k + i) / i;
    return c * pow(p, k) * pow(1.0 - p, n - k);
}

int main() {
    double pHit = 4.0 / 5.0;
    int shots = 4;
    double a = 0.0;
    for (int hits = 3; hits <= shots; hits++) a += binomProb(shots, hits, pHit);
    double b = 0.0;
    for (int misses = 3; misses <= shots; misses++) b += binomProb(shots, misses, 1.0 - pHit);
    cout << fixed << setprecision(3) << a << "\n" << b << "\n";
    return 0;
}
