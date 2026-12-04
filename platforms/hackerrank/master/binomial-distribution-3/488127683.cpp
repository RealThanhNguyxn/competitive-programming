#include <bits/stdc++.h>
using namespace std;

double binomProb(int n, int k, double p) {
    double c = 1.0;
    for (int i = 1; i <= k; i++) c = c * (n - k + i) / i;
    return c * pow(p, k) * pow(1.0 - p, n - k);
}

int main() {
    double p = 0.12;
    double a = 0.0;
    for (int k = 0; k <= 2; k++) a += binomProb(10, k, p);
    double b = 0.0;
    for (int k = 2; k <= 10; k++) b += binomProb(10, k, p);
    cout << fixed << setprecision(3) << a << "\n" << b << "\n";
    return 0;
}
