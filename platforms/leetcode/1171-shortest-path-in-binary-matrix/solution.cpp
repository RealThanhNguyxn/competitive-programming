class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        if (grid[0][0] == 1 || grid[n-1][n-1] == 1) return -1;
        if (n == 1) return 1;

        queue<pair<int, pair<int, int>>> q;
        q.push({1, {0, 0}}); // {distance, {row, col}}
        grid[0][0] = 1; // Mark as visited in-place

        while (!q.empty()) {
            int dist = q.front().first;
            int r = q.front().second.first;
            int c = q.front().second.second;
            q.pop();

            if (r == n - 1 && c == n - 1) return dist;

            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue;
                    
                    int nr = r + dr, nc = c + dc;
                    if (nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] == 0) {
                        grid[nr][nc] = 1; 
                        q.push({dist + 1, {nr, nc}});
                    }
                }
            }
        }
        return -1;
    }
};
