class Solution:
    def subarraySum(self, nums: List[int]) -> int:
        sum_ = 0
        n = len(nums)
        for i in range(n):
            start = max(0, i-nums[i])
            sum_ += sum(nums[start: i+1])
        return sum_
