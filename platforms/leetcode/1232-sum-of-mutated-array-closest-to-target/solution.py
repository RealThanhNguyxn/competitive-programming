from bisect import bisect_right


class Solution:
    def findBestValue(self, arr: list[int], target: int) -> int:
        arr.sort()
        n = len(arr)
        prefix = [0]
        for x in arr:
            prefix.append(prefix[-1] + x)

        def mutated_sum(value):
            i = bisect_right(arr, value)
            return prefix[i] + value * (n - i)

        lo, hi = 0, arr[-1]
        while lo < hi:
            mid = (lo + hi + 1) // 2
            if mutated_sum(mid) <= target:
                lo = mid
            else:
                hi = mid - 1
        best = lo
        if lo + 1 <= arr[-1]:
            if abs(mutated_sum(lo + 1) - target) < abs(mutated_sum(lo) - target):
                best = lo + 1
        return best
