#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A[3][3] = {{1, 1, 0}, {0, 1, 0}, {0, 0, 1}};
    long long R[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    int p = 100;
    while (p > 0) {
        if (p & 1) {
            long long T[3][3] = {};
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    for (int k = 0; k < 3; k++) T[i][j] += R[i][k] * A[k][j];
            memcpy(R, T, sizeof(R));
        }
        long long T[3][3] = {};
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                for (int k = 0; k < 3; k++) T[i][j] += A[i][k] * A[k][j];
        memcpy(A, T, sizeof(A));
        p >>= 1;
    }
    cout << R[0][0] << "\n" << R[0][1] << "\n" << R[1][1] << "\n" << R[2][1] << "\n" << R[2][2] << "\n";
    return 0;
}
