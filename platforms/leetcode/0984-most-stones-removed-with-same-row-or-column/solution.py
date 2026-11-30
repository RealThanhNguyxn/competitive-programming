class Solution:
    def removeStones(self, stones: list[list[int]]) -> int:
        parent = list(range(len(stones)))

        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        def union(a, b):
            root_a, root_b = find(a), find(b)
            if root_a != root_b:
                parent[root_a] = root_b

        rows = {}
        cols = {}
        for i, (x, y) in enumerate(stones):
            if x in rows:
                union(i, rows[x])
            else:
                rows[x] = i
            if y in cols:
                union(i, cols[y])
            else:
                cols[y] = i
        return len(stones) - len({find(i) for i in range(len(stones))})

