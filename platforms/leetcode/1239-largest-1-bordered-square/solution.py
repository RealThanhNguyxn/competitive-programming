class Solution:
    def largest1BorderedSquare(self, grid: list[list[int]]) -> int:
        rows = len(grid)
        cols = len(grid[0])
        right = [[0] * (cols + 1) for _ in range(rows)]
        down = [[0] * cols for _ in range(rows + 1)]
        for i in range(rows - 1, -1, -1):
            for j in range(cols - 1, -1, -1):
                if grid[i][j] == 1:
                    right[i][j] = right[i][j + 1] + 1
                    down[i][j] = down[i + 1][j] + 1
        best = 0
        for i in range(rows):
            for j in range(cols):
                side = min(rows - i, cols - j)
                while side > best:
                    if (right[i][j] >= side and down[i][j] >= side
                            and right[i + side - 1][j] >= side
                            and down[i][j + side - 1] >= side):
                        best = side
                        break
                    side -= 1
        return best * best

