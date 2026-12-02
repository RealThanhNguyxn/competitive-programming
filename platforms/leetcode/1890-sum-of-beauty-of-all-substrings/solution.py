class Solution:
    def beautySum(self, s: str) -> int:
        total = 0
        n = len(s)
        for i in range(n):
            counts = [0] * 26
            for j in range(i, n):
                counts[ord(s[j]) - 97] += 1
                present = [c for c in counts if c > 0]
                total += max(present) - min(present)
        return total
