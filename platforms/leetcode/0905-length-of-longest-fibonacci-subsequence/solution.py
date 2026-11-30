class Solution:
    def lenLongestFibSubseq(self, arr: list[int]) -> int:
        n = len(arr)
        index = {value: i for i, value in enumerate(arr)}
        dp = [[2] * n for _ in range(n)]
        best = 0
        for j in range(n):
            for i in range(j):
                prev = index.get(arr[j] - arr[i])
                if prev is not None and prev < i:
                    dp[i][j] = dp[prev][i] + 1
                    if dp[i][j] > best:
                        best = dp[i][j]
        return best if best >= 3 else 0

