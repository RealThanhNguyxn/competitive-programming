from typing import List

class Solution:
    def closestTarget(self, words: List[str], target: str, startIndex: int) -> int:
        n = len(words)
        ans = n  # sentinel

        for i, w in enumerate(words):
            if w == target:
                d = abs(i - startIndex)
                ans = min(ans, d, n - d)

        return -1 if ans == n else ans
