class Solution:
    def dominantIndex(self, nums: list[int]) -> int:
        largest = -1
        second = -1
        index = -1
        for i, value in enumerate(nums):
            if value > largest:
                second = largest
                largest = value
                index = i
            elif value > second:
                second = value
        return index if largest >= 2 * second else -1

