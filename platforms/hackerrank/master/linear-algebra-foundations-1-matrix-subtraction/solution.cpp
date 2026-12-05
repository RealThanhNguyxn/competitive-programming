#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int A[3][3] = {{1, 2, 3}, {2, 3, 4}, {1, 1, 1}};
    int B[3][3] = {{4, 5, 6}, {7, 8, 9}, {4, 5, 0}};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << A[i][j] - B[i][j] << "\n";
        }
    }
    return 0;
}
