class Solution:
    def regionsBySlashes(self, grid: list[str]) -> int:
        n = len(grid)
        size = 3 * n
        walls = [[0] * size for _ in range(size)]
        for i in range(n):
            for j in range(n):
                if grid[i][j] == '/':
                    walls[3 * i][3 * j + 2] = 1
                    walls[3 * i + 1][3 * j + 1] = 1
                    walls[3 * i + 2][3 * j] = 1
                elif grid[i][j] == '\\':
                    walls[3 * i][3 * j] = 1
                    walls[3 * i + 1][3 * j + 1] = 1
                    walls[3 * i + 2][3 * j + 2] = 1
        regions = 0
        for row in range(size):
            for col in range(size):
                if walls[row][col] == 0:
                    regions += 1
                    stack = [(row, col)]
                    walls[row][col] = 1
                    while stack:
                        x, y = stack.pop()
                        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                            nx, ny = x + dx, y + dy
                            if 0 <= nx < size and 0 <= ny < size and walls[nx][ny] == 0:
                                walls[nx][ny] = 1
                                stack.append((nx, ny))
        return regions

