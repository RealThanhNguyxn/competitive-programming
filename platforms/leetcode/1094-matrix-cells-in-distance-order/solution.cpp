class Solution {
public:
    vector<vector<int>> allCellsDistOrder(int rows, int cols, int rCenter,
                                          int cCenter) {
        vector<vector<int>> cells;
        for (int row = 0; row < rows; row++) {
            for (int column = 0; column < cols; column++) {
                cells.push_back({row, column});
            }
        }
        sort(cells.begin(), cells.end(),
             [&](const vector<int>& first, const vector<int>& second) {
                 int firstDistance =
                     abs(first[0] - rCenter) + abs(first[1] - cCenter);
                 int secondDistance =
                     abs(second[0] - rCenter) + abs(second[1] - cCenter);
                 return firstDistance < secondDistance;
             });
        return cells;
    }
};  
