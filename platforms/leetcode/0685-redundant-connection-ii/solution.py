class Solution:
    def findRedundantDirectedConnection(self, edges: list[list[int]]) -> list[int]:
        n = len(edges)
        parent = list(range(n + 1))

        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        def union(x, y):
            rx, ry = find(x), find(y)
            if rx == ry:
                return False
            parent[rx] = ry
            return True

        indegree = {}
        candidate1 = None
        candidate2 = None
        for u, v in edges:
            if v in indegree:
                candidate1 = indegree[v]
                candidate2 = [u, v]
            else:
                indegree[v] = [u, v]

        if candidate2 is not None:
            parent = list(range(n + 1))
            for u, v in edges:
                if [u, v] == candidate2:
                    continue
                if not union(u, v):
                    return candidate1
            return candidate2

        for u, v in edges:
            if not union(u, v):
                return [u, v]
        return []
