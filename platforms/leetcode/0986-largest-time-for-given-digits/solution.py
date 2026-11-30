from itertools import permutations


class Solution:
    def largestTimeFromDigits(self, arr: list[int]) -> str:
        best = ''
        for a, b, c, d in permutations(arr):
            if a <= 2 and (a < 2 or b <= 3) and c <= 5:
                time = f'{a}{b}:{c}{d}'
                if time > best:
                    best = time
        return best

