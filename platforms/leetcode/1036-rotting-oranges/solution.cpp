#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        queue<pair<int, int>> rotten_queue;
        int fresh_count = 0;

        // Step 1: Initialize the queue with all initially rotten oranges
        // and count the fresh ones.
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == 2) {
                    rotten_queue.push({r, c});
                } else if (grid[r][c] == 1) {
                    fresh_count++;
                }
            }
        }

        // Edge case: If there are no fresh oranges, it takes 0 minutes.
        if (fresh_count == 0) {
            return 0;
        }

        int minutes_passed = 0;
        // 4 directions: Up, Down, Left, Right
        vector<pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

        // Step 2: Multi-source BFS
        // The condition fresh_count > 0 prevents an extra minute from being 
        // added when the last fresh orange is processed.
        while (!rotten_queue.empty() && fresh_count > 0) {
            int current_level_size = rotten_queue.size();
            
            // Process all rotten oranges at the current minute
            for (int i = 0; i < current_level_size; ++i) {
                auto [r, c] = rotten_queue.front();
                rotten_queue.pop();

                // Check all 4 adjacent cells
                for (auto dir : directions) {
                    int next_r = r + dir.first;
                    int next_c = c + dir.second;

                    // If the adjacent cell is within bounds and has a fresh orange
                    if (next_r >= 0 && next_r < rows && next_c >= 0 && next_c < cols && grid[next_r][next_c] == 1) {
                        grid[next_r][next_c] = 2; // Make it rotten
                        fresh_count--;
                        rotten_queue.push({next_r, next_c});
                    }
                }
            }
            // Increment time after processing one entire level of spreading
            minutes_passed++;
        }

        // Step 3: Check if any fresh oranges survived
        return fresh_count == 0 ? minutes_passed : -1;
    }
};
