from collections import deque


class Solution:
    def canMouseWin(self, grid: list[str], catJump: int, mouseJump: int) -> bool:
        rows = len(grid)
        cols = len(grid[0])
        total = rows * cols
        mouse_start = cat_start = food = -1
        for r in range(rows):
            for c in range(cols):
                cell = grid[r][c]
                if cell == 'M':
                    mouse_start = r * cols + c
                elif cell == 'C':
                    cat_start = r * cols + c
                elif cell == 'F':
                    food = r * cols + c

        def jumps(start, limit):
            r, c = divmod(start, cols)
            reached = [start]
            for dr, dc in ((-1, 0), (1, 0), (0, -1), (0, 1)):
                for step in range(1, limit + 1):
                    nr = r + dr * step
                    nc = c + dc * step
                    if nr < 0 or nr >= rows or nc < 0 or nc >= cols:
                        break
                    if grid[nr][nc] == '#':
                        break
                    reached.append(nr * cols + nc)
            return reached

        mouse_moves = []
        cat_moves = []
        for pos in range(total):
            if grid[pos // cols][pos % cols] == '#':
                mouse_moves.append([])
                cat_moves.append([])
            else:
                mouse_moves.append(jumps(pos, mouseJump))
                cat_moves.append(jumps(pos, catJump))

        mouse_prev = [[] for _ in range(total)]
        cat_prev = [[] for _ in range(total)]
        for pos in range(total):
            for nxt in mouse_moves[pos]:
                mouse_prev[nxt].append(pos)
            for nxt in cat_moves[pos]:
                cat_prev[nxt].append(pos)

        mouse_win = 1
        cat_win = 2
        result = [[[0, 0] for _ in range(total)] for _ in range(total)]
        degree = [[[0, 0] for _ in range(total)] for _ in range(total)]
        queue = deque()
        for m in range(total):
            if not mouse_moves[m]:
                continue
            for c in range(total):
                if not cat_moves[c]:
                    continue
                degree[m][c][0] = len(mouse_moves[m])
                degree[m][c][1] = len(cat_moves[c])
                if m == food:
                    outcome = mouse_win
                elif c == food or m == c:
                    outcome = cat_win
                else:
                    continue
                result[m][c][0] = outcome
                result[m][c][1] = outcome
                queue.append((m, c, 0))
                queue.append((m, c, 1))

        while queue:
            m, c, turn = queue.popleft()
            outcome = result[m][c][turn]
            if turn == 0:
                for prev_cat in cat_prev[c]:
                    if result[m][prev_cat][1]:
                        continue
                    if outcome == cat_win:
                        result[m][prev_cat][1] = cat_win
                        queue.append((m, prev_cat, 1))
                    else:
                        degree[m][prev_cat][1] -= 1
                        if degree[m][prev_cat][1] == 0:
                            result[m][prev_cat][1] = mouse_win
                            queue.append((m, prev_cat, 1))
            else:
                for prev_mouse in mouse_prev[m]:
                    if result[prev_mouse][c][0]:
                        continue
                    if outcome == mouse_win:
                        result[prev_mouse][c][0] = mouse_win
                        queue.append((prev_mouse, c, 0))
                    else:
                        degree[prev_mouse][c][0] -= 1
                        if degree[prev_mouse][c][0] == 0:
                            result[prev_mouse][c][0] = cat_win
                            queue.append((prev_mouse, c, 0))

        return result[mouse_start][cat_start][0] == mouse_win
