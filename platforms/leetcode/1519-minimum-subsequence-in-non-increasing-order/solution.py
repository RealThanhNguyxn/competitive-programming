class Solution:
    def minSubsequence(self, nums: list[int]) -> list[int]:
        nums.sort(reverse=True)
        total = sum(nums)
        taken = []
        taken_sum = 0
        for num in nums:
            taken.append(num)
            taken_sum += num
            if taken_sum > total - taken_sum:
                break
        return taken
