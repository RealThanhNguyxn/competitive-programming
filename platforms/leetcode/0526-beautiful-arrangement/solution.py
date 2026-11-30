class Solution:
    def countArrangement(self, n: int) -> int:
        dp = [0] * (1 << n)
        dp[0] = 1

        for mask in range(1 << n):
            pos = mask.bit_count() + 1
            for value in range(1, n + 1):
                bit = 1 << (value - 1)
                if mask & bit:
                    continue
                if value % pos == 0 or pos % value == 0:
                    dp[mask | bit] += dp[mask]

        return dp[(1 << n) - 1]
