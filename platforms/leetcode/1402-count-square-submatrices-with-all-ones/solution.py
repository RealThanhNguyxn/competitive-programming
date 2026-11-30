class Solution:
    def countSquares(self, matrix: list[list[int]]) -> int:
        rows = len(matrix)
        cols = len(matrix[0])
        total = 0
        prev = [0] * cols
        for i in range(rows):
            curr = [0] * cols
            for j in range(cols):
                if matrix[i][j]:
                    if i == 0 or j == 0:
                        curr[j] = 1
                    else:
                        curr[j] = min(prev[j], curr[j - 1], prev[j - 1]) + 1
                    total += curr[j]
            prev = curr
        return total
