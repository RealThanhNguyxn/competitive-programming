#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A[2][2] = {{0, 1}, {-2, -3}};
    long long tr = A[0][0] + A[1][1];
    long long det = A[0][0] * A[1][1] - A[0][1] * A[1][0];
    // eigenvalues solve lambda^2 - tr*lambda + det = 0
    long long disc = tr * tr - 4 * det;
    long long s = llround(sqrt((long double)disc));
    long long l1 = (tr - s) / 2;
    long long l2 = (tr + s) / 2;
    if (l1 > l2) swap(l1, l2);
    cout << l1 << "\n" << l2 << "\n";
    return 0;
}
