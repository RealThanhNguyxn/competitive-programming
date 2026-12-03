class Solution:
    def getMaximumXor(self, nums: list[int], maximumBit: int) -> list[int]:
        mask = (1 << maximumBit) - 1
        total = 0
        for num in nums:
            total ^= num
        answer = []
        for num in reversed(nums):
            answer.append(mask ^ total)
            total ^= num
        return answer
