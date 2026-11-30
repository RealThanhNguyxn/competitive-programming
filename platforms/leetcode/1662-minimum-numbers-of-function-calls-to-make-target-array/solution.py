class Solution:
    def minOperations(self, nums: list[int]) -> int:
        increments = sum(x.bit_count() for x in nums)
        doublings = max(nums).bit_length() - 1
        return increments + max(doublings, 0)

