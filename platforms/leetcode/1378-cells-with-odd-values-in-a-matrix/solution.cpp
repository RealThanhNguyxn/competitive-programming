class Solution {
    public:
    int oddCells(int m, int n, vector<vector<int>>& indices) {
    vector<int> rowCount(m, 0);
    vector<int> columnCount(n, 0);
    for (const auto& index : indices) {
    ++rowCount[index[0]];
    ++columnCount[index[1]];
    }
    int oddRows = 0;
    for (int count : rowCount) {
    oddRows += count % 2;
    }
    int oddColumns = 0;
    for (int count : columnCount) {
    oddColumns += count % 2;
    }
    return oddRows * (n - oddColumns) + (m - oddRows) * oddColumns;
    }
    };
