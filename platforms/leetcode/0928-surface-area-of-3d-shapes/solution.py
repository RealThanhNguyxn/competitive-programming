class Solution:
    def surfaceArea(self, grid: list[list[int]]) -> int:
        n = len(grid)
        total = 0
        for i in range(n):
            for j in range(n):
                height = grid[i][j]
                if height:
                    total += 2
                    for di, dj in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        ni, nj = i + di, j + dj
                        neighbor = grid[ni][nj] if 0 <= ni < n and 0 <= nj < n else 0
                        total += max(height - neighbor, 0)
        return total

