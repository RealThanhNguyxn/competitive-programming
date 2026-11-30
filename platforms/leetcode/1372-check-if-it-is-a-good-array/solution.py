import math


class Solution:
    def isGoodArray(self, nums: list[int]) -> bool:
        g = 0
        for num in nums:
            g = math.gcd(g, num)
            if g == 1:
                return True
        return g == 1
