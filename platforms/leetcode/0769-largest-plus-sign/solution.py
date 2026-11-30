class Solution:
    def orderOfLargestPlusSign(self, n: int, mines: list[list[int]]) -> int:
        grid = [[1] * n for _ in range(n)]
        for x, y in mines:
            grid[x][y] = 0
        dp = [[n] * n for _ in range(n)]
        for r in range(n):
            count = 0
            row = grid[r]
            dp_row = dp[r]
            for c in range(n):
                count = count + 1 if row[c] else 0
                if count < dp_row[c]:
                    dp_row[c] = count
            count = 0
            for c in range(n - 1, -1, -1):
                count = count + 1 if row[c] else 0
                if count < dp_row[c]:
                    dp_row[c] = count
        for c in range(n):
            count = 0
            for r in range(n):
                count = count + 1 if grid[r][c] else 0
                if count < dp[r][c]:
                    dp[r][c] = count
            count = 0
            for r in range(n - 1, -1, -1):
                count = count + 1 if grid[r][c] else 0
                if count < dp[r][c]:
                    dp[r][c] = count
        return max(max(row) for row in dp)

