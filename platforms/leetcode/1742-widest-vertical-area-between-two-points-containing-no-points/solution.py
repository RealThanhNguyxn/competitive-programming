class Solution:
    def maxWidthOfVerticalArea(self, points: list[list[int]]) -> int:
        xs = sorted(x for x, y in points)
        best = 0
        for i in range(1, len(xs)):
            best = max(best, xs[i] - xs[i - 1])
        return best
