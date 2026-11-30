#include <bits/stdc++.h>
using namespace std;

using pii = pair<int,int>;

static const int DR[4] = {-1, 0, 1, 0};
static const int DC[4] = {0, -1, 0, 1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        long long a, b;
        cin >> n >> m >> a >> b;
        vector<string> g(n);
        for (auto &s : g) cin >> s;

        auto build = [&](int ban) -> pair<long long, vector<vector<int>>> {
            vector<vector<int>> keep(n, vector<int>(m, 0));

            // Keep all cells except banned residue, but always keep needy '#'
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < m; ++j) {
                    keep[i][j] = (((i + j) % 3) != ban) || (g[i][j] == '#');
                }
            }

            // For every banned-residue cell, if it lies on a cycle in the current kept graph,
            // delete some '.' on that cycle. Repeat until no cycle remains through that cell.
            for (int si = 0; si < n; ++si) {
                for (int sj = 0; sj < m; ++sj) {
                    if ((si + sj) % 3 != ban) continue;

                    while (true) {
                        vector<vector<pii>> prv(n, vector<pii>(m, {-1, -1}));

                        function<void(int,int)> dfs = [&](int r, int c) {
                            for (int d = 0; d < 4; ++d) {
                                int nr = r + DR[d], nc = c + DC[d];
                                if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
                                if (prv[r][c] == pii{nr, nc}) continue;
                                if (prv[nr][nc] != pii{-1, -1}) continue;
                                if (!keep[nr][nc]) continue;
                                prv[nr][nc] = {r, c};
                                dfs(nr, nc);
                            }
                        };

                        dfs(si, sj);

                        // Could not come back to (si, sj): no cycle through this cell.
                        if (prv[si][sj] == pii{-1, -1}) break;

                        // Walk back until the first ordinary '.' on that cycle.
                        int r = si, c = sj;
                        while (g[r][c] != '.') {
                            auto [nr, nc] = prv[r][c];
                            r = nr;
                            c = nc;
                        }

                        keep[r][c] = 0;
                    }
                }
            }

            long long val = 0;
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < m; ++j) {
                    if (!keep[i][j]) continue;
                    val += (g[i][j] == 'x' ? b : a); // '#' counts like ordinary, i.e. value a
                }
            }

            return {val, keep};
        };

        long long bestVal = -1;
        vector<vector<int>> bestKeep;

        for (int ban = 0; ban < 3; ++ban) {
            auto [val, keep] = build(ban);
            if (val > bestVal) {
                bestVal = val;
                bestKeep = move(keep);
            }
        }

        vector<vector<int>> vis(n, vector<int>(m, 0));
        vector<pii> ans;

        function<void(int,int)> dfs_out = [&](int r, int c) {
            vis[r][c] = 1;
            ans.push_back({r + 1, c + 1});
            for (int d = 0; d < 4; ++d) {
                int nr = r + DR[d], nc = c + DC[d];
                if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
                if (vis[nr][nc] || !bestKeep[nr][nc]) continue;
                dfs_out(nr, nc);
            }
        };

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (bestKeep[i][j] && !vis[i][j]) {
                    dfs_out(i, j);
                }
            }
        }

        cout << ans.size() << '\n';
        for (auto [r, c] : ans) {
            cout << r << ' ' << c << '\n';
        }
    }

    return 0;
}