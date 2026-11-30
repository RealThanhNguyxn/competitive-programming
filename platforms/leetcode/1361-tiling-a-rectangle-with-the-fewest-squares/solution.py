class Solution:
    def tilingRectangle(self, n: int, m: int) -> int:
        if n > m:
            n, m = m, n
        heights = [0] * m
        best = max(n, m)
        seen = {}

        def dfs(count):
            nonlocal best
            if count >= best:
                return
            state = tuple(heights)
            if seen.get(state, 1 << 30) <= count:
                return
            seen[state] = count
            min_h = min(heights)
            if min_h == n:
                best = count
                return
            idx = heights.index(min_h)
            end = idx
            while end < m and heights[end] == min_h:
                end += 1
            max_size = min(n - min_h, end - idx)
            for size in range(max_size, 0, -1):
                for k in range(idx, idx + size):
                    heights[k] += size
                dfs(count + 1)
                for k in range(idx, idx + size):
                    heights[k] -= size

        dfs(0)
        return best
