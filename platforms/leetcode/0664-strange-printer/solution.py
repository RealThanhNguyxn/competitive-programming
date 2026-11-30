from functools import lru_cache


class Solution:
    def strangePrinter(self, s: str) -> int:
        chars = []
        for ch in s:
            if not chars or chars[-1] != ch:
                chars.append(ch)
        n = len(chars)

        @lru_cache(maxsize=None)
        def dp(i, j):
            if i > j:
                return 0
            if i == j:
                return 1
            best = dp(i, j - 1) + 1
            for k in range(i, j):
                if chars[k] == chars[j]:
                    best = min(best, dp(i, k) + dp(k + 1, j - 1))
            return best

        return dp(0, n - 1)
