import math

class Solution:
    def makeIntegerBeautiful(self, n: int, target: int) -> int:
        m, p = n, 10
        while sum(map(int,str(n))) > target:
            n = int(math.ceil(n/p)*p)
            p *= 10
        return n-m
