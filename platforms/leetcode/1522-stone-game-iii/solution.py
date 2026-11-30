class Solution:
    def stoneGameIII(self, stoneValue: list[int]) -> str:
        n = len(stoneValue)
        suffix = [0] * (n + 1)
        for i in range(n - 1, -1, -1):
            suffix[i] = suffix[i + 1] + stoneValue[i]
        dp = [0] * (n + 1)
        for i in range(n - 1, -1, -1):
            best = -10 ** 9
            for take in range(1, 4):
                if i + take <= n:
                    gain = suffix[i] - suffix[i + take] - dp[i + take]
                    best = max(best, gain)
            dp[i] = best
        if dp[0] > 0:
            return "Alice"
        if dp[0] < 0:
            return "Bob"
        return "Tie"
