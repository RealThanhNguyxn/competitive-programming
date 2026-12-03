class Solution:
    def countPoints(self, points: list[list[int]], queries: list[list[int]]) -> list[int]:
        answer = []
        for cx, cy, r in queries:
            radius_squared = r * r
            count = 0
            for x, y in points:
                if (x - cx) ** 2 + (y - cy) ** 2 <= radius_squared:
                    count += 1
            answer.append(count)
        return answer
