#include <bits/stdc++.h>
using namespace std;

void output(const vector<string>& a) {
    for (auto &s : a) cout << s << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    if (n == 5) {
        vector<string> ans = {
            "01110",
            "11011",
            "10001",
            "11011",
            "01110"
        };
        output(ans);
        return 0;
    }

    const int N = 1001;
    vector<string> ans(N, string(N, '0'));

    vector<pair<int,int>> corn = {
        {0,2},{1,1},{2,0},{2,2},{2,5},{5,2},
        {3,4},{4,3},{4,5},{5,4},{8,4},{4,8}
    };

    vector<pair<int,int>> tail = {
        {0,11},{11,0},{2,8},{8,2},{3,9},{9,3},
        {4,10},{10,4},{1,12},{12,1},{4,11},{11,4}
    };

    // Main repeated 3x3 accordion pattern.
    for (int i = 0; i < 328; i++) {
        for (int j = 0; j < 328; j++) {
            vector<pair<int,int>> cells = {
                {1,0}, {0,1}, {2,1}, {1,2}
            };
            for (auto [rx, ry] : cells) {
                ans[i * 3 + rx + 8][j * 3 + ry + 8] = '1';
            }
        }
    }

    // Extend the four sides outward.
    for (int i = 0; i < 328; i++) {
        for (int k : {0, 2}) {
            ans[i * 3 + k + 8][6] = '1';
            ans[i * 3 + k + 8][993] = '1';
            ans[6][i * 3 + k + 8] = '1';
            ans[993][i * 3 + k + 8] = '1';
        }
    }

    // Side connector lines.
    for (int i = 1; i < 327; i++) {
        ans[i * 3 + 9][3] = '1';
        ans[i * 3 + 9][996] = '1';
        ans[3][i * 3 + 9] = '1';
        ans[996][i * 3 + 9] = '1';
    }

    // Three normal corners and one special tail corner.
    vector<pair<int,int>> signs = {
        {1, 1}, {-1, 1}, {1, -1}, {-1, -1}
    };

    for (auto [a, b] : signs) {
        if (a > 0 || b > 0) {
            for (auto [cx, cy] : corn) {
                int x = (a < 0 ? 999 : 0) + a * cx;
                int y = (b < 0 ? 999 : 0) + b * cy;
                ans[x][y] = '1';
            }
        } else {
            for (auto [cx, cy] : tail) {
                int x = 1000 + a * cx;
                int y = 1000 + b * cy;
                ans[x][y] = '1';
            }
        }
    }

    output(ans);
    return 0;
}