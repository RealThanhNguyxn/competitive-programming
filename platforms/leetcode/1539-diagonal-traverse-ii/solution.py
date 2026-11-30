from collections import defaultdict


class Solution:
    def findDiagonalOrder(self, nums: list[list[int]]) -> list[int]:
        diagonals = defaultdict(list)
        for i, row in enumerate(nums):
            for j, val in enumerate(row):
                diagonals[i + j].append(val)
        result = []
        for d in sorted(diagonals):
            result.extend(reversed(diagonals[d]))
        return result
