class Solution:
    def maximumScore(self, a: int, b: int, c: int) -> int:
        piles = sorted((a, b, c))
        return min((a + b + c) // 2, piles[0] + piles[1])
