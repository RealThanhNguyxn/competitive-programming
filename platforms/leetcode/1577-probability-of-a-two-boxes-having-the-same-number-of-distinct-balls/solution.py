import math


class Solution:
    def getProbability(self, balls: list[int]) -> float:
        total = sum(balls)
        n = total // 2
        k = len(balls)
        dp = [[[0] * (k + 1) for _ in range(k + 1)] for _ in range(total + 1)]
        dp[0][0][0] = 1
        for count in balls:
            new_dp = [[[0] * (k + 1) for _ in range(k + 1)] for _ in range(total + 1)]
            for used in range(total + 1):
                for d1 in range(k + 1):
                    for d2 in range(k + 1):
                        value = dp[used][d1][d2]
                        if value == 0:
                            continue
                        for x in range(count + 1):
                            new_dp[used + x][d1 + (x > 0)][d2 + (x < count)] += value * math.comb(count, x)
            dp = new_dp
        favorable = sum(dp[n][d][d] for d in range(k + 1))
        return favorable / math.comb(total, n)

