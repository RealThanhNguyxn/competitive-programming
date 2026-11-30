from bisect import bisect_right


class Solution:
    def makeArrayIncreasing(self, arr1: list[int], arr2: list[int]) -> int:
        values = sorted(set(arr2))
        size = len(arr1)
        INF = float("inf")
        dp = [INF] * (size + 1)
        dp[0] = -INF
        for x in arr1:
            nxt = [INF] * (size + 1)
            for ops in range(size + 1):
                prev = dp[ops]
                if prev == INF:
                    continue
                if x > prev and x < nxt[ops]:
                    nxt[ops] = x
                if ops < size:
                    pos = bisect_right(values, prev)
                    if pos < len(values) and values[pos] < nxt[ops + 1]:
                        nxt[ops + 1] = values[pos]
            dp = nxt
        for ops in range(size + 1):
            if dp[ops] < INF:
                return ops
        return -1

