#include <bits/stdc++.h>
using namespace std;

long long llgcd(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

void printFrac(long long n, long long d) {
    if (d < 0) { n = -n; d = -d; }
    long long g = llgcd(n, d);
    if (g > 0) { n /= g; d /= g; }
    if (d == 1) cout << n << "\n";
    else cout << n << "/" << d << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // A = [2 -1; -1 2], eigenvalues 1 and 3.
    // A^-1 eigenvalues: 1/3, 1 (smaller first). A - 4I eigenvalues: -3, -1.
    long long A[2][2] = {{2, -1}, {-1, 2}};
    long long tr = A[0][0] + A[1][1];
    long long det = A[0][0] * A[1][1] - A[0][1] * A[1][0];
    long long disc = tr * tr - 4 * det;
    long long s = llround(sqrt((long double)disc));
    long long lam[2] = {(tr - s) / 2, (tr + s) / 2};
    // eigenvalues of A^-1 as fractions 1/lam, sorted ascending
    pair<long long, long long> inv[2] = {{1, lam[0]}, {1, lam[1]}};
    sort(inv, inv + 2, [](const pair<long long, long long>& x, const pair<long long, long long>& y) {
        return (__int128)x.first * y.second < (__int128)y.first * x.second;
    });
    long long sh[2] = {lam[0] - 4, lam[1] - 4};
    sort(sh, sh + 2);
    printFrac(inv[0].first, inv[0].second);
    printFrac(inv[1].first, inv[1].second);
    cout << sh[0] << "\n" << sh[1] << "\n";
    return 0;
}
