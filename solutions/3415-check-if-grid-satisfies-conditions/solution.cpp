class Solution {
public:
    bool satisfiesConditions(vector<vector<int>>& grid) {
        for(int col = 0; col < grid[0].size(); ++col)
        {
            for(int row = 0; row < grid.size()-1; ++row)
            {
                if(grid[row][col] != grid[row+1][col])
                    return false;
            }
        }
        for(int col = 1; col < grid[0].size(); ++col)
            if(grid[0][col-1] == grid[0][col])
                return false;
                
        return true;
    }
};
