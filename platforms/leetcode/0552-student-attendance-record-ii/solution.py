class Solution:
    def checkRecord(self, n: int) -> int:
        MOD = 10 ** 9 + 7
        dp = [[0] * 3 for _ in range(2)]
        dp[0][0] = 1
        for _ in range(n):
            new = [[0] * 3 for _ in range(2)]
            for a in range(2):
                for l in range(3):
                    val = dp[a][l]
                    if val == 0:
                        continue
                    new[a][0] = (new[a][0] + val) % MOD
                    if a == 0:
                        new[1][0] = (new[1][0] + val) % MOD
                    if l < 2:
                        new[a][l + 1] = (new[a][l + 1] + val) % MOD
            dp = new
        return sum(dp[a][l] for a in range(2) for l in range(3)) % MOD
