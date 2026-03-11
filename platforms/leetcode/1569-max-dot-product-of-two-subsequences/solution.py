from typing import List
import math

class Solution:
    def maxDotProduct(self, nums1: List[int], nums2: List[int]) -> int:
        m, n = len(nums1), len(nums2)
        dp = [[-math.inf] * (n + 1) for _ in range(m + 1)]

        for i in range(m):
            for j in range(n):
                product = nums1[i] * nums2[j]
                dp[i + 1][j + 1] = max(
                    dp[i][j + 1],                    # skip nums1[i]
                    dp[i + 1][j],                    # skip nums2[j]
                    max(0, dp[i][j]) + product       # take this pair
                )

        return dp[m][n]
