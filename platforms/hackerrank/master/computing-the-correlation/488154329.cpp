#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

double pearson(long long n, long double sx, long double sy, long double sxx,
               long double syy, long double sxy) {
    long double num = (long double)n * sxy - sx * sy;
    long double den = sqrtl((long double)n * sxx - sx * sx) *
                      sqrtl((long double)n * syy - sy * sy);
    if (den == 0) return 0.0;
    return (double)(num / den);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    if (!(cin >> n)) return 0;
    long double sm = 0, sp = 0, sc = 0;
    long double smm = 0, spp = 0, scc = 0;
    long double smp = 0, spc = 0, smc = 0;
    for (long long i = 0; i < n; i++) {
        long long m, p, c;
        cin >> m >> p >> c;
        sm += m;
        sp += p;
        sc += c;
        smm += (long double)m * m;
        spp += (long double)p * p;
        scc += (long double)c * c;
        smp += (long double)m * p;
        spc += (long double)p * c;
        smc += (long double)m * c;
    }

    cout << fixed << setprecision(2) << pearson(n, sm, sp, smm, spp, smp)
         << "\n";
    cout << fixed << setprecision(2) << pearson(n, sp, sc, spp, scc, spc)
         << "\n";
    cout << fixed << setprecision(2) << pearson(n, sc, sm, scc, smm, smc)
         << "\n";
    return 0;
}
