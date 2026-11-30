class Solution:
    def stoneGameVII(self, stones: list[int]) -> int:
        n = len(stones)
        prefix = [0] * (n + 1)
        for i, stone in enumerate(stones):
            prefix[i + 1] = prefix[i] + stone
        dp = [[0] * n for _ in range(n)]
        for length in range(2, n + 1):
            for i in range(n - length + 1):
                j = i + length - 1
                remove_left = prefix[j + 1] - prefix[i + 1] - dp[i + 1][j]
                remove_right = prefix[j] - prefix[i] - dp[i][j - 1]
                dp[i][j] = max(remove_left, remove_right)
        return dp[0][n - 1]
