class Solution {
public:
    int maxCollectedFruits(vector<vector<int>>& fruits) {
        int size = fruits.size();
        int diagonalSum = 0;
        for (int i = 0; i < size; i++) {
            diagonalSum += fruits[i][i];
        }
        vector<vector<int>> transposed(size, vector<int>(size));
        for (int row = 0; row < size; row++) {
            for (int column = 0; column < size; column++) {
                transposed[column][row] = fruits[row][column];
            }
        }
        int topRightPath = maxUpperTrianglePath(fruits);
        int bottomLeftPath = maxUpperTrianglePath(transposed);
        int lastCell = fruits[size - 1][size - 1];
        return diagonalSum + topRightPath + bottomLeftPath - 2 * lastCell;
    }

private:
    int maxUpperTrianglePath(const vector<vector<int>>& grid) {
        const int unreachable = -1000000000;
        int size = grid.size();
        vector<int> previous(size, unreachable);
        previous[size - 1] = grid[0][size - 1];
        for (int row = 1; row < size; row++) {
            vector<int> current(size, unreachable);
            int firstColumn =
                (row == size - 1) ? size - 1 : max(row + 1, size - 1 - row);
            for (int column = firstColumn; column < size; column++) {
                int bestPrevious = unreachable;
                for (int delta = -1; delta <= 1; delta++) {
                    int previousColumn = column + delta;
                    if (previousColumn >= 0 && previousColumn < size) {
                        bestPrevious =
                            max(bestPrevious, previous[previousColumn]);
                    }
                }
                if (bestPrevious != unreachable) {
                    current[column] = grid[row][column] + bestPrevious;
                }
            }
            previous = current;
        }
        return previous[size - 1];
    }
};
