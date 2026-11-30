from collections import Counter


class Solution:
    def countTriplets(self, nums: list[int]) -> int:
        freq = Counter(nums)
        pairs = [0] * (1 << 16)
        for a, fa in freq.items():
            for b, fb in freq.items():
                pairs[a & b] += fa * fb
        for bit in range(16):
            step = 1 << bit
            for mask in range(1 << 16):
                if mask & step:
                    pairs[mask] += pairs[mask ^ step]
        full = (1 << 16) - 1
        total = 0
        for num in nums:
            total += pairs[full ^ num]
        return total

