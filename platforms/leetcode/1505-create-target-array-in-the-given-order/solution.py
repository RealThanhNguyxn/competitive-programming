class Solution:
    def createTargetArray(self, nums: list[int], index: list[int]) -> list[int]:
        target = []
        for num, i in zip(nums, index):
            target.insert(i, num)
        return target
