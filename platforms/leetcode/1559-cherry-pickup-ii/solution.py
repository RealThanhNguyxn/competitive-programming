class Solution:
    def cherryPickup(self, grid: list[list[int]]) -> int:
        rows = len(grid)
        cols = len(grid[0])
        negative = -10 ** 9
        dp = [[negative] * cols for _ in range(cols)]
        dp[0][cols - 1] = grid[0][0] + grid[0][cols - 1]
        for row in range(1, rows):
            new_dp = [[negative] * cols for _ in range(cols)]
            for c1 in range(cols):
                for c2 in range(cols):
                    if dp[c1][c2] == negative:
                        continue
                    for d1 in (-1, 0, 1):
                        for d2 in (-1, 0, 1):
                            n1 = c1 + d1
                            n2 = c2 + d2
                            if 0 <= n1 < cols and 0 <= n2 < cols:
                                cherries = grid[row][n1]
                                if n1 != n2:
                                    cherries += grid[row][n2]
                                new_dp[n1][n2] = max(new_dp[n1][n2], dp[c1][c2] + cherries)
            dp = new_dp
        return max(max(row) for row in dp)

