class Solution:
    def findDiagonalOrder(self, mat: list[list[int]]) -> list[int]:
        m = len(mat)
        n = len(mat[0])
        diagonals = [[] for _ in range(m + n - 1)]

        for r in range(m):
            for c in range(n):
                diagonals[r + c].append(mat[r][c])

        result = []
        for i, diagonal in enumerate(diagonals):
            if i % 2 == 0:
                result.extend(reversed(diagonal))
            else:
                result.extend(diagonal)

        return result
