#include <vector>

using namespace std;

class Solution {
private:
    void dfs(vector<vector<char>>& grid, int row, int col) {
        int num_rows = grid.size();
        int num_cols = grid[0].size();
        
        // Base cases: check out-of-bounds or if the current cell is water ('0')
        if (row < 0 || row >= num_rows || col < 0 || col >= num_cols || grid[row][col] == '0') {
            return;
        }
        
        // Mark the current land as visited by sinking it (turning it into water)
        grid[row][col] = '0';
        
        // Explore all 4 adjacent directions (up, down, left, right)
        dfs(grid, row - 1, col); // Up
        dfs(grid, row + 1, col); // Down
        dfs(grid, row, col - 1); // Left
        dfs(grid, row, col + 1); // Right
    }

public:
    int numIslands(vector<vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) {
            return 0;
        }
        
        int island_count = 0;
        int num_rows = grid.size();
        int num_cols = grid[0].size();
        
        for (int r = 0; r < num_rows; ++r) {
            for (int c = 0; c < num_cols; ++c) {
                // If we find an unvisited land cell
                if (grid[r][c] == '1') {
                    island_count++;
                    // Trigger DFS to find all connected land and mark them as visited
                    dfs(grid, r, c);
                }
            }
        }
        
        return island_count;
    }
};
