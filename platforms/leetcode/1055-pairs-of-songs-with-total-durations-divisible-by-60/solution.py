class Solution:
    def numPairsDivisibleBy60(self, time: list[int]) -> int:
        counts = [0] * 60
        pairs = 0
        for t in time:
            r = t % 60
            pairs += counts[(60 - r) % 60]
            counts[r] += 1
        return pairs

