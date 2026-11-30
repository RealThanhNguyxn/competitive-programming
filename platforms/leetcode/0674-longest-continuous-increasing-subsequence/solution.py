class Solution:
    def findLengthOfLCIS(self, nums: list[int]) -> int:
        best = 1
        current = 1
        for i in range(1, len(nums)):
            if nums[i] > nums[i - 1]:
                current += 1
            else:
                current = 1
            best = max(best, current)
        return best
