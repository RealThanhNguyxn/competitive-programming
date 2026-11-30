from functools import lru_cache


class Solution:
    def findRotateSteps(self, ring: str, key: str) -> int:
        n = len(ring)
        positions = {}
        for i, char in enumerate(ring):
            positions.setdefault(char, []).append(i)

        @lru_cache(maxsize=None)
        def dfs(key_index, ring_pos):
            if key_index == len(key):
                return 0
            best = float('inf')
            for pos in positions[key[key_index]]:
                dist = abs(pos - ring_pos)
                steps = min(dist, n - dist)
                best = min(best, steps + 1 + dfs(key_index + 1, pos))
            return best

        return dfs(0, 0)
