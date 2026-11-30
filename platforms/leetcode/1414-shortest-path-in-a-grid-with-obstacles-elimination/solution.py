from collections import deque


class Solution:
    def shortestPath(self, grid: list[list[int]], k: int) -> int:
        m = len(grid)
        n = len(grid[0])
        if k >= m + n - 2:
            return m + n - 2
        queue = deque([(0, 0, k, 0)])
        best = [[-1] * n for _ in range(m)]
        best[0][0] = k
        while queue:
            r, c, remain, steps = queue.popleft()
            if r == m - 1 and c == n - 1:
                return steps
            for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nr, nc = r + dr, c + dc
                if not (0 <= nr < m and 0 <= nc < n):
                    continue
                nxt = remain - grid[nr][nc]
                if nxt < 0:
                    continue
                if best[nr][nc] >= nxt:
                    continue
                best[nr][nc] = nxt
                queue.append((nr, nc, nxt, steps + 1))
        return -1
