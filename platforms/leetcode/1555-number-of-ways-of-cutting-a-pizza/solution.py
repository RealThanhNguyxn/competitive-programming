from functools import lru_cache


class Solution:
    def ways(self, pizza: list[str], k: int) -> int:
        mod = 10 ** 9 + 7
        rows, cols = len(pizza), len(pizza[0])
        suffix = [[0] * (cols + 1) for _ in range(rows + 1)]
        for i in range(rows - 1, -1, -1):
            for j in range(cols - 1, -1, -1):
                suffix[i][j] = (pizza[i][j] == "A") + suffix[i + 1][j] + suffix[i][j + 1] - suffix[i + 1][j + 1]

        @lru_cache(maxsize=None)
        def dp(r: int, c: int, pieces: int) -> int:
            if suffix[r][c] == 0:
                return 0
            if pieces == 1:
                return 1
            total = 0
            for nr in range(r + 1, rows):
                if suffix[r][c] - suffix[nr][c] > 0:
                    total += dp(nr, c, pieces - 1)
            for nc in range(c + 1, cols):
                if suffix[r][c] - suffix[r][nc] > 0:
                    total += dp(r, nc, pieces - 1)
            return total % mod

        return dp(0, 0, k)
