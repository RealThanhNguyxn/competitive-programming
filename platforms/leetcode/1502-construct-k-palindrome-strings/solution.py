from collections import Counter


class Solution:
    def canConstruct(self, s: str, k: int) -> bool:
        if len(s) < k:
            return False
        odd = sum(count % 2 for count in Counter(s).values())
        return odd <= k
