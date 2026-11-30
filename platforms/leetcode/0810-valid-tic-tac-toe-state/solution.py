class Solution:
    def validTicTacToe(self, board: list[str]) -> bool:
        x_count = sum(row.count("X") for row in board)
        o_count = sum(row.count("O") for row in board)
        if o_count > x_count or x_count > o_count + 1:
            return False

        def wins(player: str) -> bool:
            line = player * 3
            for i in range(3):
                if board[i] == line:
                    return True
                if board[0][i] + board[1][i] + board[2][i] == line:
                    return True
            if board[0][0] + board[1][1] + board[2][2] == line:
                return True
            return board[0][2] + board[1][1] + board[2][0] == line

        if wins("X") and x_count != o_count + 1:
            return False
        if wins("O") and x_count != o_count:
            return False
        return True

