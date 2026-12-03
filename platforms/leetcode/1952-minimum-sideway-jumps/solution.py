class Solution:
    def minSideJumps(self, obstacles: list[int]) -> int:
        INF = float('inf')
        dp = [1, 0, 1]
        for point in range(1, len(obstacles)):
            blocked = obstacles[point]
            if blocked:
                dp[blocked - 1] = INF
            best = min(dp)
            for lane in range(3):
                if blocked != lane + 1:
                    dp[lane] = min(dp[lane], best + 1)
        return min(dp)
