class Solution:
    def numWays(self, words: list[str], target: str) -> int:
        mod = 10 ** 9 + 7
        m = len(words[0])
        t = len(target)
        counts = [[0] * 26 for _ in range(m)]
        for word in words:
            for k, ch in enumerate(word):
                counts[k][ord(ch) - 97] += 1

        dp = [0] * (t + 1)
        dp[0] = 1
        for k in range(m):
            for i in range(min(k, t - 1), -1, -1):
                dp[i + 1] = (dp[i + 1] + dp[i] * counts[k][ord(target[i]) - 97]) % mod
        return dp[t]
