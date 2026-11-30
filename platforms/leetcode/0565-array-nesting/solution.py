class Solution:
    def arrayNesting(self, nums: list[int]) -> int:
        best = 0
        for i in range(len(nums)):
            if nums[i] < 0:
                continue
            length = 0
            j = i
            while nums[j] >= 0:
                length += 1
                nums[j], j = -1, nums[j]
            best = max(best, length)
        return best
