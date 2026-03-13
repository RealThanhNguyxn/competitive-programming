class Solution(object):
    def maxProfit(self, n, edges, score):
        """
        :type n: int
        :type edges: List[List[int]]
        :type score: List[int]
        :rtype: int
        """
        prerequisites = [0] * n
        for u, v in edges:
            prerequisites[v] |= 1 << u
        
        dp = [-1] * (1 << n)
        dp[0] = 0
        
        for mask in range(1 << n):
            if dp[mask] == -1:
                continue
            pos = bin(mask).count('1') + 1
            for node in range(n):
                if not (mask & (1 << node)):
                    if (prerequisites[node] & mask) == prerequisites[node]:
                        new_mask = mask | (1 << node)
                        new_profit = dp[mask] + score[node] * pos
                        if new_profit > dp[new_mask]:
                            dp[new_mask] = new_profit
        return dp[(1 << n) - 1]
