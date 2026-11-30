class Solution:
    def numSubmatrixSumTarget(self, matrix: list[list[int]], target: int) -> int:
        rows = len(matrix)
        cols = len(matrix[0])
        count = 0
        for top in range(rows):
            col_sums = [0] * cols
            for bottom in range(top, rows):
                for c in range(cols):
                    col_sums[c] += matrix[bottom][c]
                prefix = 0
                seen = {0: 1}
                for s in col_sums:
                    prefix += s
                    count += seen.get(prefix - target, 0)
                    seen[prefix] = seen.get(prefix, 0) + 1
        return count

