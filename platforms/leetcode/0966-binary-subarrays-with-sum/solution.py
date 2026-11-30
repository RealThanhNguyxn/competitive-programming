class Solution:
    def numSubarraysWithSum(self, nums: list[int], goal: int) -> int:
        counts = {0: 1}
        prefix = 0
        total = 0
        for value in nums:
            prefix += value
            total += counts.get(prefix - goal, 0)
            counts[prefix] = counts.get(prefix, 0) + 1
        return total

