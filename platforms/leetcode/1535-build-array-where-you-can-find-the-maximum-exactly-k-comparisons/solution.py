class Solution:
    def numOfArrays(self, n: int, m: int, k: int) -> int:
        mod = 10 ** 9 + 7
        if k == 0:
            return 0
        dp = [[0] * (k + 1) for _ in range(m + 1)]
        for j in range(1, m + 1):
            dp[j][1] = 1
        for _ in range(1, n):
            nxt = [[0] * (k + 1) for _ in range(m + 1)]
            for c in range(1, k + 1):
                prefix = 0
                for j in range(1, m + 1):
                    if c + 1 <= k:
                        nxt[j][c + 1] = (nxt[j][c + 1] + prefix) % mod
                    prefix = (prefix + dp[j][c]) % mod
                    nxt[j][c] = (nxt[j][c] + dp[j][c] * j) % mod
            dp = nxt
        return sum(dp[j][k] for j in range(1, m + 1)) % mod
