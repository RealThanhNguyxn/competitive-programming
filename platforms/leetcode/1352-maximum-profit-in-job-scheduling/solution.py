from bisect import bisect_right


class Solution:
    def jobScheduling(self, startTime: list[int], endTime: list[int], profit: list[int]) -> int:
        jobs = sorted(zip(endTime, startTime, profit))
        ends = [end for end, _, _ in jobs]
        dp = [0] * (len(jobs) + 1)
        for i, (end, start, value) in enumerate(jobs):
            prev = bisect_right(ends, start, 0, i)
            dp[i + 1] = max(dp[i], dp[prev] + value)
        return dp[len(jobs)]

