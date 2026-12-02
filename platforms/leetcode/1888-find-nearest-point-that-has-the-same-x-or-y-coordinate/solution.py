class Solution:
    def nearestValidPoint(self, x: int, y: int, points: list[list[int]]) -> int:
        best_index = -1
        best_distance = float("inf")
        for i, (px, py) in enumerate(points):
            if px == x or py == y:
                distance = abs(px - x) + abs(py - y)
                if distance < best_distance:
                    best_distance = distance
                    best_index = i
        return best_index
