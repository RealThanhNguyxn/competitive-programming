#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // Rows permuted (1,2,3) -> (2,3,1): a 3-cycle = two swaps, sign +1.
    const long long given = -6;
    int perm[3] = {1, 2, 0}; // new row i takes old row perm[i]
    long long sign = 1;
    for (int i = 0; i < 3; i++)
        for (int j = i + 1; j < 3; j++)
            if (perm[i] > perm[j]) sign = -sign;
    cout << sign * given << "\n";
    return 0;
}
