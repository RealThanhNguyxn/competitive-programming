import math


class Solution:
    def nthMagicalNumber(self, n: int, a: int, b: int) -> int:
        lcm = a * b // math.gcd(a, b)
        low, high = 1, n * min(a, b)
        while low < high:
            mid = (low + high) // 2
            count = mid // a + mid // b - mid // lcm
            if count >= n:
                high = mid
            else:
                low = mid + 1
        return low % (10 ** 9 + 7)

