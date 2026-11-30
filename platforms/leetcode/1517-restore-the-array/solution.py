class Solution:
    def numberOfArrays(self, s: str, k: int) -> int:
        mod = 10 ** 9 + 7
        n = len(s)
        dp = [0] * (n + 1)
        dp[0] = 1
        for i in range(n):
            if s[i] == "0" or dp[i] == 0:
                continue
            num = 0
            for j in range(i, min(n, i + 10)):
                num = num * 10 + int(s[j])
                if num > k:
                    break
                dp[j + 1] = (dp[j + 1] + dp[i]) % mod
        return dp[n]
