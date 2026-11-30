import math


class Solution:
    def mirrorReflection(self, p: int, q: int) -> int:
        divisor = math.gcd(p, q)
        horizontal = p // divisor
        vertical = q // divisor
        if horizontal % 2 == 1 and vertical % 2 == 1:
            return 1
        if horizontal % 2 == 1:
            return 0
        return 2

