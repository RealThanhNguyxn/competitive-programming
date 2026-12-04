#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int A[2][2] = {{1, 2}, {2, 3}};
    int B[2][2] = {{4, 5}, {7, 8}};
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            int s = 0;
            for (int k = 0; k < 2; k++) s += A[i][k] * B[k][j];
            cout << s << "\n";
        }
    }
    return 0;
}
