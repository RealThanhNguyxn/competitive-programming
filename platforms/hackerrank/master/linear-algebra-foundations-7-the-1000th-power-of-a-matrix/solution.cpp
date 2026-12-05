#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A[2][2] = {{-2, -9}, {1, 4}};
    long long R[2][2] = {{1, 0}, {0, 1}};
    int p = 1000;
    while (p > 0) {
        if (p & 1) {
            long long T[2][2] = {};
            for (int i = 0; i < 2; i++)
                for (int j = 0; j < 2; j++)
                    for (int k = 0; k < 2; k++) T[i][j] += R[i][k] * A[k][j];
            memcpy(R, T, sizeof(R));
        }
        long long T[2][2] = {};
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++)
                for (int k = 0; k < 2; k++) T[i][j] += A[i][k] * A[k][j];
        memcpy(A, T, sizeof(A));
        p >>= 1;
    }
    cout << R[0][0] << "\n" << R[0][1] << "\n" << R[1][0] << "\n" << R[1][1] << "\n";
    return 0;
}
