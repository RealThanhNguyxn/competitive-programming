class Solution {
public:
    vector<vector<int>> highestPeak(vector<vector<int>>& isWater) {
        int m = isWater.size();
        int n = isWater[0].size();
        vector<vector<int>> height(m, vector<int>(n, -1));
        queue<pair<int,int>> q;
        
        // Initialize BFS with all water cells
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (isWater[i][j] == 1) {
                    height[i][j] = 0;
                    q.emplace(i, j);
                }
            }
        }
        
        // Directions: right, down, left, up
        int dirs[4][2] = {{0,1}, {1,0}, {0,-1}, {-1,0}};
        
        // BFS expansion
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            
            for (auto &d : dirs) {
                int nr = r + d[0];
                int nc = c + d[1];
                if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                if (height[nr][nc] != -1) continue;
                height[nr][nc] = height[r][c] + 1;
                q.emplace(nr, nc);
            }
        }
        
        return height;
    }
};
