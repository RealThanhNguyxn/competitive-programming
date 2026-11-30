from collections import deque


class Solution:
    def minFlips(self, mat: list[list[int]]) -> int:
        m = len(mat)
        n = len(mat[0])
        start = 0
        for i in range(m):
            for j in range(n):
                if mat[i][j]:
                    start |= 1 << (i * n + j)
        if start == 0:
            return 0
        flips = []
        for i in range(m):
            for j in range(n):
                mask = 1 << (i * n + j)
                for di, dj in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    ni, nj = i + di, j + dj
                    if 0 <= ni < m and 0 <= nj < n:
                        mask |= 1 << (ni * n + nj)
                flips.append(mask)
        queue = deque([start])
        seen = {start}
        steps = 0
        while queue:
            steps += 1
            for _ in range(len(queue)):
                state = queue.popleft()
                for mask in flips:
                    nxt = state ^ mask
                    if nxt == 0:
                        return steps
                    if nxt not in seen:
                        seen.add(nxt)
                        queue.append(nxt)
        return -1
