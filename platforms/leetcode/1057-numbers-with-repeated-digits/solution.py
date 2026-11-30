from functools import lru_cache


class Solution:
    def numDupDigitsAtMostN(self, n: int) -> int:
        digits = list(map(int, str(n)))

        @lru_cache(maxsize=None)
        def dfs(pos, mask, tight, started):
            if pos == len(digits):
                return 1 if started else 0
            limit = digits[pos] if tight else 9
            total = 0
            for d in range(limit + 1):
                next_tight = tight and d == limit
                if not started and d == 0:
                    total += dfs(pos + 1, mask, next_tight, False)
                elif not (mask >> d) & 1:
                    total += dfs(pos + 1, mask | (1 << d), next_tight, True)
            return total

        return n - dfs(0, 0, True, False)

