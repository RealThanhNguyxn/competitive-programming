from collections import deque


class Solution:
    def minimumMoves(self, grid: list[list[int]]) -> int:
        n = len(grid)

        def free(r, c):
            return 0 <= r < n and 0 <= c < n and grid[r][c] == 0

        target = (n - 1, n - 2, 0)
        queue = deque([(0, 0, 0, 0)])
        seen = {(0, 0, 0)}
        while queue:
            r, c, vertical, moves = queue.popleft()
            if (r, c, vertical) == target:
                return moves
            if vertical:
                if free(r, c + 1) and free(r + 1, c + 1):
                    self._visit(r, c + 1, 1, moves + 1, queue, seen)
                    self._visit(r, c, 0, moves + 1, queue, seen)
                if free(r + 2, c):
                    self._visit(r + 1, c, 1, moves + 1, queue, seen)
            else:
                if free(r, c + 2):
                    self._visit(r, c + 1, 0, moves + 1, queue, seen)
                if free(r + 1, c) and free(r + 1, c + 1):
                    self._visit(r + 1, c, 0, moves + 1, queue, seen)
                    self._visit(r, c, 1, moves + 1, queue, seen)
        return -1

    def _visit(self, r, c, vertical, moves, queue, seen):
        state = (r, c, vertical)
        if state not in seen:
            seen.add(state)
            queue.append((r, c, vertical, moves))

