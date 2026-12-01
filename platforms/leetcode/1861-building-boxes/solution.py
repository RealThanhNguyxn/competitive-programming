class Solution:
    def minimumBoxes(self, n: int) -> int:
        level = 0
        while (level + 1) * (level + 2) * (level + 3) // 6 <= n:
            level += 1
        remaining = n - level * (level + 1) * (level + 2) // 6
        floor = level * (level + 1) // 2
        extra = 0
        while extra * (extra + 1) // 2 < remaining:
            extra += 1
        return floor + extra
