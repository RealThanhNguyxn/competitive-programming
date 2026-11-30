from collections import deque


class Solution:
    def minPushBox(self, grid: list[list[str]]) -> int:
        m = len(grid)
        n = len(grid[0])
        for i in range(m):
            for j in range(n):
                if grid[i][j] == "S":
                    sr, sc = i, j
                elif grid[i][j] == "B":
                    br, bc = i, j
                elif grid[i][j] == "T":
                    tr, tc = i, j
        start = (br, bc, sr, sc)
        queue = deque([(br, bc, sr, sc, 0)])
        seen = {start}
        while queue:
            br, bc, pr, pc, pushes = queue.popleft()
            if (br, bc) == (tr, tc):
                return pushes
            for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                npr, npc = pr + dr, pc + dc
                if not (0 <= npr < m and 0 <= npc < n):
                    continue
                if grid[npr][npc] == "#":
                    continue
                if (npr, npc) == (br, bc):
                    nbr, nbc = br + dr, bc + dc
                    if not (0 <= nbr < m and 0 <= nbc < n):
                        continue
                    if grid[nbr][nbc] == "#":
                        continue
                    state = (nbr, nbc, br, bc)
                    if state not in seen:
                        seen.add(state)
                        queue.append((nbr, nbc, br, bc, pushes + 1))
                else:
                    state = (br, bc, npr, npc)
                    if state not in seen:
                        seen.add(state)
                        queue.appendleft((br, bc, npr, npc, pushes))
        return -1
