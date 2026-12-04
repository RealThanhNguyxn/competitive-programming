#include <bits/stdc++.h>
using namespace std;

double Phi(double z) { return 0.5 * (1.0 + erf(z / sqrt(2.0))); }

int main() {
    double mu = 20.0, sigma = 2.0;
    double p1 = Phi((19.5 - mu) / sigma);
    double p2 = Phi((22.0 - mu) / sigma) - Phi((20.0 - mu) / sigma);
    cout << setprecision(3) << fixed << p1 << "\n" << p2 << "\n";
    return 0;
}
