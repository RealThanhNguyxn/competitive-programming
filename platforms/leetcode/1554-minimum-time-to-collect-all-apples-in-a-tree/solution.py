from collections import defaultdict


class Solution:
    def minTime(self, n: int, edges: list[list[int]], hasApple: list[bool]) -> int:
        graph = defaultdict(list)
        for a, b in edges:
            graph[a].append(b)
            graph[b].append(a)
        parent = [-1] * n
        order = [0]
        for node in order:
            for neighbor in graph[node]:
                if neighbor != parent[node]:
                    parent[neighbor] = node
                    order.append(neighbor)
        total = 0
        has = hasApple[:]
        for node in reversed(order):
            if node != 0 and has[node]:
                total += 2
                has[parent[node]] = True
        return total
