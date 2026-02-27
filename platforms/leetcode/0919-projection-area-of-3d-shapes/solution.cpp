#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int projectionArea(vector<vector<int>>& grid) {
        int n = grid.size();
        int topArea = 0, frontArea = 0, sideArea = 0;
        
        // Top view: count all cells > 0
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] > 0) {
                    topArea++;
                }
            }
        }
        
        // Side view (per row): max in each row
        for (int i = 0; i < n; i++) {
            int rowMax = 0;
            for (int j = 0; j < n; j++) {
                rowMax = max(rowMax, grid[i][j]);
            }
            sideArea += rowMax;
        }
        
        // Front view (per column): max in each column
        for (int j = 0; j < n; j++) {
            int colMax = 0;
            for (int i = 0; i < n; i++) {
                colMax = max(colMax, grid[i][j]);
            }
            frontArea += colMax;
        }
        
        return topArea + sideArea + frontArea;
    }
};
