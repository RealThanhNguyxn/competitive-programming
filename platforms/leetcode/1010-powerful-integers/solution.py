class Solution:
    def powerfulIntegers(self, x: int, y: int, bound: int) -> list[int]:
        powers_x = [1]
        while x != 1 and powers_x[-1] * x <= bound:
            powers_x.append(powers_x[-1] * x)
        powers_y = [1]
        while y != 1 and powers_y[-1] * y <= bound:
            powers_y.append(powers_y[-1] * y)
        result = set()
        for a in powers_x:
            for b in powers_y:
                if a + b <= bound:
                    result.add(a + b)
        return list(result)

