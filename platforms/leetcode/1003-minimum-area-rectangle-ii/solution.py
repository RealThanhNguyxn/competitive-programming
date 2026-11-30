from collections import defaultdict


class Solution:
    def minAreaFreeRect(self, points: list[list[int]]) -> float:
        groups = defaultdict(list)
        n = len(points)
        for i in range(n):
            for j in range(i + 1, n):
                x1, y1 = points[i]
                x2, y2 = points[j]
                key = (x1 + x2, y1 + y2, (x1 - x2) ** 2 + (y1 - y2) ** 2)
                groups[key].append((i, j))
        best = float('inf')
        for pairs in groups.values():
            for a in range(len(pairs)):
                for b in range(a + 1, len(pairs)):
                    p1 = points[pairs[a][0]]
                    p3 = points[pairs[b][0]]
                    p4 = points[pairs[b][1]]
                    area = abs((p3[0] - p1[0]) * (p4[1] - p1[1]) - (p3[1] - p1[1]) * (p4[0] - p1[0]))
                    if area > 0:
                        best = min(best, area)
        return best if best != float('inf') else 0.0

