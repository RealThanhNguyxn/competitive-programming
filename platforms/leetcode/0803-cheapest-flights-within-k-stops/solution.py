class Solution:
    def findCheapestPrice(self, n: int, flights: list[list[int]], src: int, dst: int, k: int) -> int:
        dist = [float("inf")] * n
        dist[src] = 0
        for _ in range(k + 1):
            next_dist = dist[:]
            for start, end, price in flights:
                if dist[start] + price < next_dist[end]:
                    next_dist[end] = dist[start] + price
            dist = next_dist
        return -1 if dist[dst] == float("inf") else dist[dst]

