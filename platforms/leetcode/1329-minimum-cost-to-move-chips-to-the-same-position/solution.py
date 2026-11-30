class Solution:
    def minCostToMoveChips(self, position: list[int]) -> int:
        even = 0
        for pos in position:
            if pos % 2 == 0:
                even += 1
        return min(even, len(position) - even)

