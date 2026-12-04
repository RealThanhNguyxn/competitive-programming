#include <bits/stdc++.h>
using namespace std;

pair<long long, long long> eig2x2(long long a00, long long a01, long long a10, long long a11) {
    long long tr = a00 + a11;
    long long det = a00 * a11 - a01 * a10;
    long long disc = tr * tr - 4 * det;
    long long s = llround(sqrt((long double)disc));
    long long l1 = (tr - s) / 2;
    long long l2 = (tr + s) / 2;
    if (l1 > l2) swap(l1, l2);
    return {l1, l2};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A[2][2] = {{2, -1}, {-1, 2}};
    long long B[2][2];
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            B[i][j] = A[i][0] * A[0][j] + A[i][1] * A[1][j];
    auto ea = eig2x2(A[0][0], A[0][1], A[1][0], A[1][1]);
    auto eb = eig2x2(B[0][0], B[0][1], B[1][0], B[1][1]);
    cout << ea.first << "\n" << ea.second << "\n" << eb.first << "\n" << eb.second << "\n";
    return 0;
}
