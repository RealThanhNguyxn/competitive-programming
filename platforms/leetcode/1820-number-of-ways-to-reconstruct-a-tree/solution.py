class Solution:
    def checkWays(self, pairs: list[list[int]]) -> int:
        neighbors = {}
        for x, y in pairs:
            neighbors.setdefault(x, set()).add(y)
            neighbors.setdefault(y, set()).add(x)
        node_count = len(neighbors)
        root = max(neighbors, key=lambda node: len(neighbors[node]))
        if len(neighbors[root]) != node_count - 1:
            return 0
        ways = 1
        for node, near in neighbors.items():
            if node == root:
                continue
            parent = None
            parent_degree = None
            for other in near:
                degree = len(neighbors[other])
                if degree >= len(near) and (parent_degree is None or degree < parent_degree):
                    parent = other
                    parent_degree = degree
            if parent is None:
                return 0
            if parent_degree == len(near):
                ways = 2
            if not near - {parent} <= neighbors[parent]:
                return 0
        return ways
