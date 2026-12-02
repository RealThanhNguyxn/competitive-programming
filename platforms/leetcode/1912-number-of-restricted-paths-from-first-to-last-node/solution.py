import heapq


class Solution:
    def countRestrictedPaths(self, n: int, edges: list[list[int]]) -> int:
        mod = 10 ** 9 + 7
        graph = [[] for _ in range(n + 1)]
        for u, v, w in edges:
            graph[u].append((v, w))
            graph[v].append((u, w))
        dist = [float("inf")] * (n + 1)
        dist[n] = 0
        heap = [(0, n)]
        while heap:
            d, u = heapq.heappop(heap)
            if d > dist[u]:
                continue
            for v, w in graph[u]:
                if dist[v] > d + w:
                    dist[v] = d + w
                    heapq.heappush(heap, (dist[v], v))
        order = sorted(range(1, n + 1), key=lambda x: dist[x])
        ways = [0] * (n + 1)
        ways[n] = 1
        for u in order:
            for v, w in graph[u]:
                if dist[v] < dist[u]:
                    ways[u] = (ways[u] + ways[v]) % mod
        return ways[1]
