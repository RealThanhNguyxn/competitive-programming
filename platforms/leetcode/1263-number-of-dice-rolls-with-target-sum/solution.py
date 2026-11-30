class Solution:
    def numRollsToTarget(self, n: int, k: int, target: int) -> int:
        mod = 10 ** 9 + 7
        dp = [0] * (target + 1)
        dp[0] = 1
        for _ in range(n):
            new = [0] * (target + 1)
            window = 0
            for s in range(1, target + 1):
                window = (window + dp[s - 1]) % mod
                if s - 1 - k >= 0:
                    window = (window - dp[s - 1 - k]) % mod
                new[s] = window
            dp = new
        return dp[target]

