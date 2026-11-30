class Solution:
    def countRoutes(self, locations: list[int], start: int, finish: int, fuel: int) -> int:
        mod = 10 ** 9 + 7
        n = len(locations)
        cost = [[abs(locations[i] - locations[j]) for j in range(n)] for i in range(n)]
        dp = [[0] * (fuel + 1) for _ in range(n)]
        for f in range(fuel + 1):
            for i in range(n):
                total = 1 if i == finish else 0
                row = cost[i]
                for j in range(n):
                    if i != j and row[j] <= f:
                        total += dp[j][f - row[j]]
                dp[i][f] = total % mod
        return dp[start][fuel]

