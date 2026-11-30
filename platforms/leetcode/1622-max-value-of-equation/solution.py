from collections import deque


class Solution:
    def findMaxValueOfEquation(self, points: list[list[int]], k: int) -> int:
        queue = deque()
        answer = -10 ** 18
        for j, (x, y) in enumerate(points):
            while queue and x - points[queue[0]][0] > k:
                queue.popleft()
            if queue:
                i = queue[0]
                answer = max(answer, points[i][1] - points[i][0] + y + x)
            value = y - x
            while queue and points[queue[-1]][1] - points[queue[-1]][0] <= value:
                queue.pop()
            queue.append(j)
        return answer

