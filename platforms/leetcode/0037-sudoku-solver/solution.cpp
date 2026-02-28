class Solution {
    void populate(vector<vector<char>> &board, bool (&row)[9][9], bool (&col)[9][9], bool (&square)[9][9])
    {
        for (int i = 0; i < 9; i++)
        {
            for (int j = 0; j < 9; j++)
            {
                if (board[i][j] != '.')
                {
                    int curr = board[i][j] - '1';
                    row[i][curr] = true;
                    col[j][curr] = true;
                    square[(i / 3) * 3 + (j / 3)][curr] = true;
                }
            }
        }
    }

    bool isValid(int value, int rowIndex, int colIndex, bool (&row)[9][9], bool (&col)[9][9], bool (&square)[9][9])
    {
        return !(row[rowIndex][value] || col[colIndex][value] || square[(rowIndex / 3) * 3 + (colIndex / 3)][value]);
    }

    bool rec(int flattenedIndex, vector<vector<char>> &board, bool (&row)[9][9], bool (&col)[9][9], bool (&square)[9][9])
    {
        // placed at every index
        if (flattenedIndex == 81)
            return true;

        // calc row and col index from flattened index
        int rowIndex = flattenedIndex / 9, colIndex = flattenedIndex % 9;

        // number already present
        if (board[rowIndex][colIndex] != '.')
            return rec(flattenedIndex + 1, board, row, col, square);

        // trying out all possible 9 values at the current pos
        for (int i = 1; i <= 9; i++)
        {
            if (isValid(i - 1, rowIndex, colIndex, row, col, square))
            {
                // logic is, '0' plus one, means the next character and thats what we want
                board[rowIndex][colIndex] = '0' + i;

                // mark that position in the row, col, square
                row[rowIndex][i - 1] = true;
                col[colIndex][i - 1] = true;
                square[(rowIndex / 3) * 3 + (colIndex / 3)][i - 1] = true;

                if (rec(flattenedIndex + 1, board, row, col, square))
                    return true;

                // reset the board IMPORTANT - PREVIOUSLY MISSED
                board[rowIndex][colIndex] = '.';

                // unmark
                row[rowIndex][i - 1] = false;
                col[colIndex][i - 1] = false;
                square[(rowIndex / 3) * 3 + (colIndex / 3)][i - 1] = false;
            }
        }

        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        bool row[9][9] = {false}, col[9][9] = {false}, square[9][9] = {false};
        populate(board, row, col, square);
        rec(0, board, row, col, square);
    }
};
