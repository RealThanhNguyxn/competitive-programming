class Solution:
    def maximumUniqueSubarray(self, nums: list[int]) -> int:
        seen = set()
        left = 0
        total = 0
        best = 0
        for right, num in enumerate(nums):
            while num in seen:
                seen.remove(nums[left])
                total -= nums[left]
                left += 1
            seen.add(num)
            total += num
            best = max(best, total)
        return best
