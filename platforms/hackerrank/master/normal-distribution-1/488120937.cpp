#include <bits/stdc++.h>
using namespace std;

double Phi(double z) { return 0.5 * (1.0 + erf(z / sqrt(2.0))); }

int main() {
    double mu = 30.0, sigma = 4.0;
    double p1 = Phi((40.0 - mu) / sigma);
    double p2 = 1.0 - Phi((21.0 - mu) / sigma);
    double p3 = Phi((35.0 - mu) / sigma) - Phi((30.0 - mu) / sigma);
    cout << setprecision(3) << fixed << p1 << "\n" << p2 << "\n" << p3 << "\n";
    return 0;
}
