class Solution:
    def makesquare(self, matchsticks: list[int]) -> bool:
        total = sum(matchsticks)
        if total % 4 != 0:
            return False
        side = total // 4
        n = len(matchsticks)

        dp = [-1] * (1 << n)
        dp[0] = 0

        for mask in range(1 << n):
            if dp[mask] < 0:
                continue
            for i in range(n):
                if mask & (1 << i):
                    continue
                if dp[mask] + matchsticks[i] > side:
                    continue
                dp[mask | (1 << i)] = (dp[mask] + matchsticks[i]) % side

        return dp[(1 << n) - 1] == 0
