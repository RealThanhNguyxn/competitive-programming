from collections import Counter
from functools import lru_cache
from itertools import combinations


class Solution:
    def minimumIncompatibility(self, nums: list[int], k: int) -> int:
        n = len(nums)
        m = n // k
        if max(Counter(nums).values()) > k:
            return -1

        valid = {}
        for combo in combinations(range(n), m):
            values = [nums[i] for i in combo]
            if len(set(values)) == m:
                mask = 0
                for i in combo:
                    mask |= 1 << i
                valid[mask] = max(values) - min(values)

        by_lowest = [[] for _ in range(n)]
        for mask in valid:
            lowest = (mask & -mask).bit_length() - 1
            by_lowest[lowest].append(mask)

        inf = 10 ** 9

        @lru_cache(maxsize=None)
        def dp(mask):
            if mask == 0:
                return 0
            lowest = (mask & -mask).bit_length() - 1
            best = inf
            for sub in by_lowest[lowest]:
                if sub & mask == sub:
                    rest = dp(mask ^ sub)
                    if rest < inf:
                        best = min(best, valid[sub] + rest)
            return best

        result = dp((1 << n) - 1)
        return -1 if result >= inf else result
