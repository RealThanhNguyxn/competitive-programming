class Solution:
    def placedCoins(self, edges: List[List[int]], cost: List[int]) -> List[int]:
        
        ans, graph = [1] * len(cost), defaultdict(list)

        for  a, b in edges:
                graph[a].append(b)
                graph[b].append(a)

        def dp(node: int) -> List[int]:

            coins, cost[node] = [cost[node]], 0

            for child in graph[node]:
                if cost[child] == 0: continue
                coins.extend(dp(child))
            coins.sort()

            if len(coins) >= 3:
                (n1, n2), (p3, p2, p1) = coins[:2], coins[-3:]
                ans[node] = max(0, n1 * n2 * p1, p1 * p2 * p3)

            if len(coins) <= 5: return coins
            return [n1, n2, p3, p2, p1]

        dp(0)

        return ans
