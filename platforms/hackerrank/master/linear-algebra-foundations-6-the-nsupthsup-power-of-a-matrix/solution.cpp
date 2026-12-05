#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A[3][3] = {{1, 1, 0}, {0, 1, 0}, {0, 0, 1}};
    long long A2[3][3] = {};
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            for (int k = 0; k < 3; k++) A2[i][j] += A[i][k] * A[k][j];
    // (0,1) entry: A2[0][1] + x * A[0][1] = 0
    long long x = -A2[0][1] / A[0][1];
    // (0,0) entry: A2[0][0] + x * A[0][0] + y = 0
    long long y = -A2[0][0] - x * A[0][0];
    cout << x << "\n" << y << "\n";
    return 0;
}
