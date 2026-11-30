import math
from collections import Counter
from functools import lru_cache


class Solution:
    def numSquarefulPerms(self, nums: list[int]) -> int:
        counts = Counter(nums)
        values = list(counts)
        graph = {}
        for v in values:
            graph[v] = {w for w in values if math.isqrt(v + w) ** 2 == v + w}

        @lru_cache(maxsize=None)
        def dfs(last, state):
            if sum(state) == 0:
                return 1
            total = 0
            for i, w in enumerate(values):
                if state[i] == 0:
                    continue
                if last != -1 and w not in graph[values[last]]:
                    continue
                nxt = list(state)
                nxt[i] -= 1
                total += dfs(i, tuple(nxt))
            return total

        return dfs(-1, tuple(counts[v] for v in values))

