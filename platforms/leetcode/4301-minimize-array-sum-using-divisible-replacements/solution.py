class Solution:
    def minArraySum(self, nums: list[int]) -> int:
        freq = {}
        for x in nums:
            freq[x] = freq.get(x, 0) + 1
        limit = max(freq)
        present = [False] * (limit + 1)
        for value in freq:
            present[value] = True
        best = [0] * (limit + 1)
        total = 0
        for divisor in sorted(freq):
            for multiple in range(divisor, limit + 1, divisor):
                if present[multiple] and best[multiple] == 0:
                    best[multiple] = divisor
                    total += divisor * freq[multiple]
        return total

