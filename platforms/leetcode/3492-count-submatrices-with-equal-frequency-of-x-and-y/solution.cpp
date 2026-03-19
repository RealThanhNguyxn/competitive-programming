class Solution {
public:
    int numberOfSubmatrices(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int ans = 0;
        
        // 2D Prefix sum arrays
        vector<vector<int>> dpX(m + 1, vector<int>(n + 1, 0));
        vector<vector<int>> dpY(m + 1, vector<int>(n + 1, 0));
        
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                // Determine current cell value
                int currentX = (grid[i][j] == 'X') ? 1 : 0;
                int currentY = (grid[i][j] == 'Y') ? 1 : 0;
                
                // 2D Prefix Sum Formula (1-indexed to handle out-of-bounds easily)
                dpX[i+1][j+1] = dpX[i][j+1] + dpX[i+1][j] - dpX[i][j] + currentX;
                dpY[i+1][j+1] = dpY[i][j+1] + dpY[i+1][j] - dpY[i][j] + currentY;
                
                // Check conditions
                if (dpX[i+1][j+1] > 0 && dpX[i+1][j+1] == dpY[i+1][j+1]) {
                    ans++;
                }
            }
        }
        
        return ans;
    }
};
