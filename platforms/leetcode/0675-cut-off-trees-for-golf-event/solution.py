from collections import deque


class Solution:
    def cutOffTree(self, forest: list[list[int]]) -> int:
        m = len(forest)
        n = len(forest[0])
        trees = []
        for r in range(m):
            for c in range(n):
                if forest[r][c] > 1:
                    trees.append((forest[r][c], r, c))
        trees.sort()

        def bfs(sr, sc, tr, tc):
            if sr == tr and sc == tc:
                return 0
            queue = deque([(sr, sc, 0)])
            seen = {(sr, sc)}
            while queue:
                r, c, d = queue.popleft()
                for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    nr = r + dr
                    nc = c + dc
                    if 0 <= nr < m and 0 <= nc < n and forest[nr][nc] != 0 and (nr, nc) not in seen:
                        if nr == tr and nc == tc:
                            return d + 1
                        seen.add((nr, nc))
                        queue.append((nr, nc, d + 1))
            return -1

        total = 0
        sr, sc = 0, 0
        for _, r, c in trees:
            steps = bfs(sr, sc, r, c)
            if steps == -1:
                return -1
            total += steps
            sr, sc = r, c
        return total
