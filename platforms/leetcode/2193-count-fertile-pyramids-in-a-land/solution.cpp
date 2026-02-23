class Solution {
private:
    inline int count(vector<vector<int>> grid) {
        const int m = grid.size(), n = grid[0].size();
        int cnt = 0;
        for(int i = 1; i < m; ++i){
            for(int j = 1; j < n - 1; ++j){
                if(grid[i][j] && grid[i - 1][j]){
                    grid[i][j] += min(grid[i - 1][j - 1] , grid[i - 1][j + 1]);
                    cnt += grid[i][j] - 1;
                }
            }
        }
        return cnt;
    }
public:
    int countPyramids(vector<vector<int>>& grid) {
        int res = count(grid);
        reverse(grid.begin() , grid.end());
        res += count(grid);
        return res;
    }
};
