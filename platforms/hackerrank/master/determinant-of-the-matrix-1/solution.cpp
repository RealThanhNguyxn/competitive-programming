#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int n = 5;
    long long a[n][n] = {
        {3, 0, 0, -2, 4},
        {0, 2, 0, 0, 0},
        {0, -1, 0, 5, -3},
        {-4, 0, 1, 0, 6},
        {0, -1, 0, 3, 2}
    };
    // Bareiss fraction-free elimination
    long long sign = 1;
    for (int k = 0; k < n - 1; k++) {
        if (a[k][k] == 0) {
            int piv = -1;
            for (int i = k + 1; i < n; i++) if (a[i][k] != 0) { piv = i; break; }
            if (piv < 0) { cout << 0 << "\n"; return 0; }
            for (int j = 0; j < n; j++) swap(a[piv][j], a[k][j]);
            sign = -sign;
        }
        for (int i = k + 1; i < n; i++) {
            for (int j = k + 1; j < n; j++) {
                __int128 num = (__int128)a[i][j] * a[k][k] - (__int128)a[i][k] * a[k][j];
                long long den = (k == 0) ? 1 : a[k - 1][k - 1];
                a[i][j] = (long long)(num / den);
            }
        }
        for (int i = k + 1; i < n; i++) a[i][k] = 0;
    }
    cout << sign * a[n - 1][n - 1] << "\n";
    return 0;
}
