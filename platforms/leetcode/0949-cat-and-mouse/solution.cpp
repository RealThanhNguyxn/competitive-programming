class Solution {
public:
    static constexpr int DRAW = 0;
    static constexpr int MOUSE_WIN = 1;
    static constexpr int CAT_WIN = 2;

    int catMouseGame(vector<vector<int>>& graph) {
        int n = graph.size();
        
        // color[mouse][cat][turn]
        vector<vector<vector<int>>> color(
            n, vector<vector<int>>(n, vector<int>(2, DRAW))
        );
        
        // degree[mouse][cat][turn]
        vector<vector<vector<int>>> degree(
            n, vector<vector<int>>(n, vector<int>(2))
        );

        // Initialize degree
        for (int m = 0; m < n; ++m) {
            for (int c = 0; c < n; ++c) {
                degree[m][c][0] = graph[m].size();  // mouse moves
                degree[m][c][1] = graph[c].size();  // cat moves
                
                // Cat cannot go to hole (node 0)
                for (int nei : graph[c]) {
                    if (nei == 0) {
                        degree[m][c][1]--;
                    }
                }
            }
        }

        queue<tuple<int,int,int>> q;

        // Terminal states
        for (int i = 0; i < n; ++i) {
            for (int t = 0; t < 2; ++t) {
                // Mouse at hole → Mouse wins
                color[0][i][t] = MOUSE_WIN;
                q.emplace(0, i, t);

                if (i > 0) {
                    // Cat catches mouse → Cat wins
                    color[i][i][t] = CAT_WIN;
                    q.emplace(i, i, t);
                }
            }
        }

        while (!q.empty()) {
            auto [m, c, t] = q.front();
            q.pop();

            int result = color[m][c][t];
            int prevTurn = 1 - t;

            // Find parent states
            if (prevTurn == 0) {
                // Previous was mouse move
                for (int pm : graph[m]) {
                    if (color[pm][c][prevTurn] != DRAW) continue;

                    if (result == MOUSE_WIN) {
                        color[pm][c][prevTurn] = MOUSE_WIN;
                        q.emplace(pm, c, prevTurn);
                    } else {
                        degree[pm][c][prevTurn]--;
                        if (degree[pm][c][prevTurn] == 0) {
                            color[pm][c][prevTurn] = CAT_WIN;
                            q.emplace(pm, c, prevTurn);
                        }
                    }
                }
            } else {
                // Previous was cat move
                for (int pc : graph[c]) {
                    if (pc == 0) continue; // cat can't go to hole
                    if (color[m][pc][prevTurn] != DRAW) continue;

                    if (result == CAT_WIN) {
                        color[m][pc][prevTurn] = CAT_WIN;
                        q.emplace(m, pc, prevTurn);
                    } else {
                        degree[m][pc][prevTurn]--;
                        if (degree[m][pc][prevTurn] == 0) {
                            color[m][pc][prevTurn] = MOUSE_WIN;
                            q.emplace(m, pc, prevTurn);
                        }
                    }
                }
            }
        }

        return color[1][2][0];
    }
};
