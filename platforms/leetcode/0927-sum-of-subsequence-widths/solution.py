class Solution:
    def sumSubseqWidths(self, nums: list[int]) -> int:
        mod = 10 ** 9 + 7
        nums.sort()
        n = len(nums)
        total = 0
        power = 1
        for i, value in enumerate(nums):
            total = (total + value * (power - pow(2, n - 1 - i, mod))) % mod
            power = power * 2 % mod
        return total

