class Solution:
    def countTriplets(self, arr: list[int]) -> int:
        total = 0
        prefix = 0
        counts = {0: 1}
        sums = {0: 0}
        for k, val in enumerate(arr):
            prefix ^= val
            total += counts.get(prefix, 0) * k - sums.get(prefix, 0)
            counts[prefix] = counts.get(prefix, 0) + 1
            sums[prefix] = sums.get(prefix, 0) + k + 1
        return total
