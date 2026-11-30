class Solution:
    def minDistance(self, houses: list[int], k: int) -> int:
        houses.sort()
        n = len(houses)
        prefix = [0] * (n + 1)
        for i, house in enumerate(houses):
            prefix[i + 1] = prefix[i] + house
        cost = [[0] * n for _ in range(n)]
        for i in range(n):
            for j in range(i, n):
                mid = (i + j) // 2
                left = houses[mid] * (mid - i) - (prefix[mid] - prefix[i])
                right = (prefix[j + 1] - prefix[mid + 1]) - houses[mid] * (j - mid)
                cost[i][j] = left + right
        inf = 10 ** 18
        dp = [[inf] * (k + 1) for _ in range(n + 1)]
        dp[0][0] = 0
        for i in range(1, n + 1):
            dp[i][1] = cost[0][i - 1]
        for mailboxes in range(2, k + 1):
            for i in range(mailboxes, n + 1):
                for j in range(mailboxes - 1, i):
                    dp[i][mailboxes] = min(dp[i][mailboxes], dp[j][mailboxes - 1] + cost[j][i - 1])
        return dp[n][k]

