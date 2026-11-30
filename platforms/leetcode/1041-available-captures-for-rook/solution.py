class Solution:
    def numRookCaptures(self, board: list[list[str]]) -> int:
        for r in range(8):
            for c in range(8):
                if board[r][c] == 'R':
                    rook = (r, c)
        captures = 0
        for dr, dc in ((-1, 0), (1, 0), (0, -1), (0, 1)):
            r, c = rook
            while True:
                r += dr
                c += dc
                if not (0 <= r < 8 and 0 <= c < 8):
                    break
                if board[r][c] != '.':
                    if board[r][c] == 'p':
                        captures += 1
                    break
        return captures

