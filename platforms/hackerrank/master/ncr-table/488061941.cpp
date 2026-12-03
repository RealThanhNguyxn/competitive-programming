#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000000;

vector<int> solve(int n) {
    static vector<vector<int>> table;
    static bool built = false;
    if (!built) {
        const int max_n = 1000;
        table.assign(max_n + 1, vector<int>(max_n + 1, 0));
        for (int i = 0; i <= max_n; ++i) {
            table[i][0] = 1;
            table[i][i] = 1;
            for (int j = 1; j < i; ++j) {
                table[i][j] = (table[i - 1][j - 1] + table[i - 1][j]) % MOD;
            }
        }
        built = true;
    }
    vector<int> row(n + 1);
    for (int r = 0; r <= n; ++r) row[r] = table[n][r];
    return row;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        cin >> n;
        vector<int> row = solve(n);
        for (int i = 0; i < (int)row.size(); ++i) {
            if (i > 0) cout << ' ';
            cout << row[i];
        }
        cout << '\n';
    }
    return 0;
}
