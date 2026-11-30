class Solution:
    def minDifference(self, nums: list[int]) -> int:
        n = len(nums)
        if n <= 4:
            return 0
        nums.sort()
        answer = nums[-1] - nums[0]
        for i in range(4):
            answer = min(answer, nums[n - 4 + i] - nums[i])
        return answer

