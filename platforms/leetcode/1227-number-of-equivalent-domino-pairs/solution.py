class Solution:
    def numEquivDominoPairs(self, dominoes: list[list[int]]) -> int:
        counts = {}
        pairs = 0
        for a, b in dominoes:
            key = (a, b) if a <= b else (b, a)
            pairs += counts.get(key, 0)
            counts[key] = counts.get(key, 0) + 1
        return pairs

