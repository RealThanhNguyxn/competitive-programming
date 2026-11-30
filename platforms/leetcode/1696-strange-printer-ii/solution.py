from collections import deque


class Solution:
    def isPrintable(self, targetGrid: list[list[int]]) -> bool:
        m = len(targetGrid)
        n = len(targetGrid[0])
        colors = set()
        for row in targetGrid:
            colors.update(row)

        bounds = {}
        for r in range(m):
            for c in range(n):
                color = targetGrid[r][c]
                if color not in bounds:
                    bounds[color] = [r, r, c, c]
                else:
                    box = bounds[color]
                    box[0] = min(box[0], r)
                    box[1] = max(box[1], r)
                    box[2] = min(box[2], c)
                    box[3] = max(box[3], c)

        graph = {color: set() for color in colors}
        indegree = {color: 0 for color in colors}
        for color in colors:
            top, bottom, left, right = bounds[color]
            for r in range(top, bottom + 1):
                for c in range(left, right + 1):
                    other = targetGrid[r][c]
                    if other != color and other not in graph[color]:
                        graph[color].add(other)
                        indegree[other] += 1

        queue = deque(color for color in colors if indegree[color] == 0)
        seen = 0
        while queue:
            color = queue.popleft()
            seen += 1
            for other in graph[color]:
                indegree[other] -= 1
                if indegree[other] == 0:
                    queue.append(other)

        return seen == len(colors)
