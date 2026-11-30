class Solution:
    def nearestPalindromic(self, n: str) -> str:
        length = len(n)
        num = int(n)
        candidates = set()
        candidates.add(10 ** (length - 1) - 1)
        candidates.add(10 ** length + 1)
        prefix = int(n[:(length + 1) // 2])
        for delta in (-1, 0, 1):
            half = str(prefix + delta)
            if length % 2 == 0:
                pal = half + half[::-1]
            else:
                pal = half + half[-2::-1]
            candidates.add(int(pal))
        candidates.discard(num)
        return str(min(candidates, key=lambda x: (abs(x - num), x)))
