class Solution:
    def findLength(self, nums1: list[int], nums2: list[int]) -> int:
        dp = [0] * (len(nums2) + 1)
        best = 0
        for value1 in nums1:
            for j in range(len(nums2), 0, -1):
                if value1 == nums2[j - 1]:
                    dp[j] = dp[j - 1] + 1
                    best = max(best, dp[j])
                else:
                    dp[j] = 0
        return best

