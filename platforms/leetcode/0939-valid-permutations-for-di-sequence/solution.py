class Solution:
    def numPermsDISequence(self, s: str) -> int:
        mod = 10 ** 9 + 7
        n = len(s)
        dp = [0] * (n + 1)
        dp[0] = 1
        for i in range(1, n + 1):
            new = [0] * (n + 1)
            total = 0
            if s[i - 1] == 'I':
                for j in range(i + 1):
                    new[j] = total
                    total = (total + dp[j]) % mod
            else:
                total = sum(dp[:i]) % mod
                for j in range(i + 1):
                    new[j] = total
                    total = (total - dp[j]) % mod
            dp = new
        return sum(dp) % mod

