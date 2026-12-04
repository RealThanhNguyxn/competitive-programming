#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A[2][2] = {{0, 1}, {-2, -3}};
    long long tr = A[0][0] + A[1][1];
    long long det = A[0][0] * A[1][1] - A[0][1] * A[1][0];
    long long disc = tr * tr - 4 * det;
    long long s = llround(sqrt((long double)disc));
    long long lam[2] = {(tr - s) / 2, (tr + s) / 2};
    long long comp[2];
    for (int i = 0; i < 2; i++) {
        // eigenvector (1, t): (A[0][0]-lam)*1 + A[0][1]*t = 0
        comp[i] = (lam[i] - A[0][0]) / A[0][1];
    }
    if (comp[0] > comp[1]) swap(comp[0], comp[1]);
    cout << comp[0] << "\n" << comp[1] << "\n";
    return 0;
}
