class Solution:
    def profitableSchemes(self, n: int, minProfit: int, group: list[int], profit: list[int]) -> int:
        mod = 10 ** 9 + 7
        dp = [[0] * (minProfit + 1) for _ in range(n + 1)]
        dp[0][0] = 1
        for members, gain in zip(group, profit):
            for used in range(n - members, -1, -1):
                for earned in range(minProfit, -1, -1):
                    reached = min(minProfit, earned + gain)
                    dp[used + members][reached] = (dp[used + members][reached] + dp[used][earned]) % mod
        return sum(dp[used][minProfit] for used in range(n + 1)) % mod

