#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long choose[21][21] = {};
    for (int i = 0; i <= 20; ++i) {
        choose[i][0] = choose[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            choose[i][j] = choose[i - 1][j - 1] + choose[i - 1][j];
        }
    }

    int test_cases;
    if (!(cin >> test_cases)) return 0;
    while (test_cases--) {
        int x, y;
        long long k;
        cin >> x >> y >> k;
        string path;
        while (x > 0 || y > 0) {
            if (x == 0) {
                path.push_back('V');
                --y;
            } else if (y == 0) {
                path.push_back('H');
                --x;
            } else {
                long long paths_with_h = choose[x - 1 + y][x - 1];
                if (k < paths_with_h) {
                    path.push_back('H');
                    --x;
                } else {
                    k -= paths_with_h;
                    path.push_back('V');
                    --y;
                }
            }
        }
        cout << path << '\n';
    }
    return 0;
}
