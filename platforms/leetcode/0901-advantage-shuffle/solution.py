class Solution:
    def advantageCount(self, nums1: list[int], nums2: list[int]) -> list[int]:
        n = len(nums1)
        order = sorted(range(n), key=lambda i: nums2[i])
        result = [None] * n
        losers = []
        target = 0
        for value in sorted(nums1):
            if target < n and value > nums2[order[target]]:
                result[order[target]] = value
                target += 1
            else:
                losers.append(value)
        for i in range(n):
            if result[i] is None:
                result[i] = losers.pop()
        return result

