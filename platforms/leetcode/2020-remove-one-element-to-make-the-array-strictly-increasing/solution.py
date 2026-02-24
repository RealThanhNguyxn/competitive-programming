class Solution:
    def canBeIncreasing(self, nums: List[int]) -> bool:
        if len(nums) == 2:
            return True

        negative_position = None
        for i in range(0, len(nums)-1):
            difference = nums[i+1] - nums[i]
            if difference <= 0:
                if negative_position is not None:
                    return False
                negative_position = i

        if negative_position is None:
            return True

        if negative_position == 0:
            return True
        if negative_position >= len(nums) - 2:
            return True

        if nums[negative_position -1] < nums[negative_position +1]:
            return True

        if nums[negative_position] < nums[negative_position + 2]:
            return True

        return False
        
