import math


class Solution:
    def visiblePoints(self, points: list[list[int]], angle: int, location: list[int]) -> int:
        x0, y0 = location
        same = 0
        angles = []
        for x, y in points:
            if x == x0 and y == y0:
                same += 1
            else:
                angles.append(math.degrees(math.atan2(y - y0, x - x0)) % 360)
        angles.sort()
        angles += [a + 360 for a in angles]
        n = len(angles) // 2
        best = 0
        right = 0
        for left in range(n):
            if right < left:
                right = left
            while right < left + n and angles[right] - angles[left] <= angle:
                right += 1
            best = max(best, right - left)
        return same + best
