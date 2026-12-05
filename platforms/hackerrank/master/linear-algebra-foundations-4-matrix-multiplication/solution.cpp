#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int A[3][3] = {{1, 2, 3}, {2, 3, 4}, {1, 1, 1}};
    int B[3][3] = {{4, 5, 6}, {7, 8, 9}, {4, 5, 7}};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int s = 0;
            for (int k = 0; k < 3; k++) s += A[i][k] * B[k][j];
            cout << s << "\n";
        }
    }
    return 0;
}
