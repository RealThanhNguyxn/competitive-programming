class Solution:
    def largestSumOfAverages(self, nums: list[int], k: int) -> float:
        n = len(nums)
        prefix = [0.0] * (n + 1)
        for i, num in enumerate(nums):
            prefix[i + 1] = prefix[i] + num
        dp = [[0.0] * (k + 1) for _ in range(n + 1)]
        for i in range(1, n + 1):
            dp[i][1] = prefix[i] / i
        for groups in range(2, k + 1):
            for i in range(groups, n + 1):
                best = 0.0
                for j in range(groups - 1, i):
                    value = dp[j][groups - 1] + (prefix[i] - prefix[j]) / (i - j)
                    if value > best:
                        best = value
                dp[i][groups] = best
        return dp[n][k]

