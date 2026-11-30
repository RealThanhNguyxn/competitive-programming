from bisect import bisect_left, bisect_right


class Solution:
    def stoneGameV(self, stoneValue: list[int]) -> int:
        n = len(stoneValue)
        prefix = [0]
        for value in stoneValue:
            prefix.append(prefix[-1] + value)
        dp = [[0] * n for _ in range(n)]
        neg = -10 ** 18
        left_max = [neg] * n
        left_ptr = [i - 1 for i in range(n)]
        right_max = [neg] * n
        right_ptr = [j for j in range(n)]
        for length in range(2, n + 1):
            for i in range(n - length + 1):
                j = i + length - 1
                threshold = prefix[i] + prefix[j + 1]
                hi = min(bisect_right(prefix, threshold // 2) - 2, j - 1)
                while left_ptr[i] < hi:
                    left_ptr[i] += 1
                    k = left_ptr[i]
                    value = prefix[k + 1] - prefix[i] + dp[i][k]
                    if value > left_max[i]:
                        left_max[i] = value
                lo = max(bisect_left(prefix, (threshold + 1) // 2) - 1, i)
                while right_ptr[j] > lo:
                    right_ptr[j] -= 1
                    k = right_ptr[j]
                    value = dp[k + 1][j] - prefix[k + 1]
                    if value > right_max[j]:
                        right_max[j] = value
                best = 0
                if left_ptr[i] >= i:
                    best = left_max[i]
                if right_ptr[j] <= j - 1:
                    candidate = prefix[j + 1] + right_max[j]
                    if candidate > best:
                        best = candidate
                dp[i][j] = best
        return dp[0][n - 1]

