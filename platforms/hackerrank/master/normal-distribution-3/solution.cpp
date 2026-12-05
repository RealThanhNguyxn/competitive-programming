#include <bits/stdc++.h>
using namespace std;

double Phi(double z) { return 0.5 * (1.0 + erf(z / sqrt(2.0))); }

int main() {
    double mu = 70.0, sigma = 10.0;
    double higher80 = (1.0 - Phi((80.0 - mu) / sigma)) * 100.0;
    double pass = (1.0 - Phi((60.0 - mu) / sigma)) * 100.0;
    double fail = Phi((60.0 - mu) / sigma) * 100.0;
    cout << setprecision(2) << fixed << higher80 << "\n" << pass << "\n" << fail << "\n";
    return 0;
}
