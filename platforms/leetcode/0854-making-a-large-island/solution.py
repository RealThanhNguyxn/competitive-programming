class Solution:
    def largestIsland(self, grid: list[list[int]]) -> int:
        n = len(grid)
        island = [[0] * n for _ in range(n)]
        sizes = [0]
        for r in range(n):
            for c in range(n):
                if grid[r][c] == 0 or island[r][c] != 0:
                    continue
                island_id = len(sizes)
                size = 0
                stack = [(r, c)]
                island[r][c] = island_id
                while stack:
                    x, y = stack.pop()
                    size += 1
                    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        nx, ny = x + dx, y + dy
                        if 0 <= nx < n and 0 <= ny < n:
                            if grid[nx][ny] == 1 and island[nx][ny] == 0:
                                island[nx][ny] = island_id
                                stack.append((nx, ny))
                sizes.append(size)
        best = max(sizes)
        for r in range(n):
            for c in range(n):
                if grid[r][c] == 1:
                    continue
                seen = set()
                total = 1
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    nx, ny = r + dx, c + dy
                    if 0 <= nx < n and 0 <= ny < n:
                        neighbor = island[nx][ny]
                        if neighbor != 0 and neighbor not in seen:
                            seen.add(neighbor)
                            total += sizes[neighbor]
                if total > best:
                    best = total
        return best

