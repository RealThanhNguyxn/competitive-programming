#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<string> g = {"000110001010", "111011110001", "111010010010", "100000000100"};
    int R = g.size(), C = g[0].size(), comps = 0;
    vector<vector<int>> seen(R, vector<int>(C, 0));
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (g[r][c] != '1' || seen[r][c]) continue;
            comps++;
            queue<pair<int,int>> q;
            q.push({r, c}); seen[r][c] = 1;
            while (!q.empty()) {
                auto [y, x] = q.front(); q.pop();
                const int dy[4] = {1,-1,0,0}, dx[4] = {0,0,1,-1};
                for (int k = 0; k < 4; k++) {
                    int ny = y + dy[k], nx = x + dx[k];
                    if (ny < 0 || ny >= R || nx < 0 || nx >= C) continue;
                    if (g[ny][nx] == '1' && !seen[ny][nx]) { seen[ny][nx] = 1; q.push({ny, nx}); }
                }
            }
        }
    cout << comps;
    return 0;
}
