from collections import Counter


class Solution:
    def minSetSize(self, arr: list[int]) -> int:
        target = len(arr) // 2
        removed = 0
        count = 0
        for freq in sorted(Counter(arr).values(), reverse=True):
            removed += freq
            count += 1
            if removed >= target:
                return count
        return count
