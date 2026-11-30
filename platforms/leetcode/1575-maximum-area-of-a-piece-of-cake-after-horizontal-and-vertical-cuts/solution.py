class Solution:
    def maxArea(self, h: int, w: int, horizontalCuts: list[int], verticalCuts: list[int]) -> int:
        horizontalCuts.sort()
        verticalCuts.sort()
        max_height = 0
        previous = 0
        for cut in horizontalCuts:
            max_height = max(max_height, cut - previous)
            previous = cut
        max_height = max(max_height, h - previous)
        max_width = 0
        previous = 0
        for cut in verticalCuts:
            max_width = max(max_width, cut - previous)
            previous = cut
        max_width = max(max_width, w - previous)
        return (max_height * max_width) % (10 ** 9 + 7)

