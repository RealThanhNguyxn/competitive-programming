from functools import lru_cache
from math import gcd


class Solution:
    def maxScore(self, nums: list[int]) -> int:
        m = len(nums)

        @lru_cache(maxsize=None)
        def best(mask):
            used = bin(mask).count("1")
            if used == m:
                return 0
            op = used // 2 + 1
            result = 0
            for i in range(m):
                if mask & (1 << i):
                    continue
                for j in range(i + 1, m):
                    if not mask & (1 << j):
                        score = op * gcd(nums[i], nums[j])
                        score += best(mask | (1 << i) | (1 << j))
                        result = max(result, score)
            return result

        return best(0)
