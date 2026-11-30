class Solution:
    def dieSimulator(self, n: int, rollMax: list[int]) -> int:
        MOD = 10 ** 9 + 7
        dp = [[0] * 6 for _ in range(n + 1)]
        total = [0] * (n + 1)
        total[0] = 1
        for i in range(1, n + 1):
            for j in range(6):
                limit = rollMax[j]
                if i - 1 - limit < 0:
                    dp[i][j] = total[i - 1]
                else:
                    dp[i][j] = (
                        total[i - 1]
                        - total[i - 1 - limit]
                        + dp[i - 1 - limit][j]
                    ) % MOD
            total[i] = sum(dp[i]) % MOD
        return total[n]

