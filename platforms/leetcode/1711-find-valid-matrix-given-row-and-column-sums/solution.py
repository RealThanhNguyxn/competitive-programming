class Solution:
    def restoreMatrix(self, rowSum: list[int], colSum: list[int]) -> list[list[int]]:
        rows = rowSum[:]
        cols = colSum[:]
        m = len(rows)
        n = len(cols)
        matrix = [[0] * n for _ in range(m)]
        i = 0
        j = 0
        while i < m and j < n:
            value = min(rows[i], cols[j])
            matrix[i][j] = value
            rows[i] -= value
            cols[j] -= value
            if rows[i] == 0:
                i += 1
            if cols[j] == 0:
                j += 1
        return matrix
