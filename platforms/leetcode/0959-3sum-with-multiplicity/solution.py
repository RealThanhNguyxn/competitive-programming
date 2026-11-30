from math import comb


class Solution:
    def threeSumMulti(self, arr: list[int], target: int) -> int:
        mod = 10 ** 9 + 7
        counts = [0] * 101
        for value in arr:
            counts[value] += 1
        total = 0
        for x in range(101):
            if counts[x] == 0:
                continue
            for y in range(x, 101):
                if counts[y] == 0:
                    continue
                z = target - x - y
                if z < y or z > 100 or counts[z] == 0:
                    continue
                if x == y == z:
                    total += comb(counts[x], 3)
                elif x == y:
                    total += comb(counts[x], 2) * counts[z]
                elif y == z:
                    total += counts[x] * comb(counts[y], 2)
                else:
                    total += counts[x] * counts[y] * counts[z]
        return total % mod

