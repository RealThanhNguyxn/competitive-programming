#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> cols(m, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cin >> cols[j][i];
    for (int j = 0; j < m; j++) {
        sort(cols[j].begin(), cols[j].end());
        // Lower median: smallest minimizer of the sum of absolute deviations.
        cout << cols[j][(n - 1) / 2] << (j + 1 == m ? '\n' : ' ');
    }
    return 0;
}
