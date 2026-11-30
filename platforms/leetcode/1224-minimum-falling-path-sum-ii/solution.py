class Solution:
    def minFallingPathSum(self, grid: list[list[int]]) -> int:
        n = len(grid)
        if n == 1:
            return grid[0][0]
        prev = grid[0][:]
        for i in range(1, n):
            min1 = min2 = 10 ** 9
            col1 = -1
            for j in range(n):
                if prev[j] < min1:
                    min2 = min1
                    min1 = prev[j]
                    col1 = j
                elif prev[j] < min2:
                    min2 = prev[j]
            curr = [0] * n
            for j in range(n):
                best = min2 if j == col1 else min1
                curr[j] = grid[i][j] + best
            prev = curr
        return min(prev)
