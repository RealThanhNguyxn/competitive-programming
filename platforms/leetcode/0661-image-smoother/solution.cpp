class Solution {
    public:
    vector<vector<int>> imageSmoother(vector<vector<int>>& img) {
    int rows = int(img.size());
    int columns = int(img[0].size());
    vector<vector<int>> prefix(rows + 1, vector<int>(columns + 1, 0));
    for (int row = 0; row < rows; ++row) {
    for (int column = 0; column < columns; ++column) {
    prefix[row + 1][column + 1] = img[row][column] + prefix[row][column + 1] + prefix[row + 1][column] - prefix[row][column];
    }
    }
    vector<vector<int>> smoothed(rows, vector<int>(columns));
    for (int row = 0; row < rows; ++row) {
    int top = max(0, row - 1);
    int bottom = min(rows - 1, row + 1);
    for (int column = 0; column < columns; ++column) {
    int left = max(0, column - 1);
    int right = min(columns - 1, column + 1);
    int sum = prefix[bottom + 1][right + 1] - prefix[top][right + 1] - prefix[bottom + 1][left] + prefix[top][left];
    int count = (bottom - top + 1) * (right - left + 1);
    smoothed[row][column] = sum / count;
    }
    }
    return smoothed;
    }
    };
