class Solution:
    def spiralMatrixIII(self, rows: int, cols: int, rStart: int, cStart: int) -> list[list[int]]:
        result = [[rStart, cStart]]
        directions = [(0, 1), (1, 0), (0, -1), (-1, 0)]
        row, col = rStart, cStart
        steps = 1
        direction = 0
        while len(result) < rows * cols:
            for _ in range(2):
                dr, dc = directions[direction % 4]
                for _ in range(steps):
                    row += dr
                    col += dc
                    if 0 <= row < rows and 0 <= col < cols:
                        result.append([row, col])
                direction += 1
            steps += 1
        return result

