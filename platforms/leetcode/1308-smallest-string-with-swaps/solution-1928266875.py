class UnionFind:
    def __init__(self, size):
        # Initially, every element is its own parent (its own set)
        self.parent = list(range(size))
        # Rank is used to keep the tree flat
        self.rank = [0] * size

    def find(self, i):
        """Find the root of the set containing i, with path compression."""
        if self.parent[i] == i:
            return i
        # Path compression: make the node point directly to the root
        self.parent[i] = self.find(self.parent[i])
        return self.parent[i]

    def union(self, i, j):
        """Merge the sets containing i and j."""
        root_i = self.find(i)
        root_j = self.find(j)

        if root_i != root_j:
            # Union by rank: attach the smaller tree under the larger tree
            if self.rank[root_i] > self.rank[root_j]:
                self.parent[root_j] = root_i
            elif self.rank[root_i] < self.rank[root_j]:
                self.parent[root_i] = root_j
            else:
                self.parent[root_i] = root_j
                self.rank[root_j] += 1


class Solution:
    def smallestStringWithSwaps(self, s: str, pairs: List[List[int]]) -> str:
        n = len(s)
        uf = UnionFind(size=n)
        for i, j in pairs:
            uf.union(i, j)

        family = dict()
        for i in range(n):
            p = uf.find(i)
            if p not in family:
                family[p] = {
                    'ids': [],
                    'chars': []
                }
            family[p]['ids'].append(i)
            family[p]['chars'].append(s[i])

        res = [None] * n
        for p in family:
            family[p]['ids'].sort()
            family[p]['chars'].sort()
            for i in range(len(family[p]['ids'])):
                res[family[p]['ids'][i]] = family[p]['chars'][i]
        return ''.join(res)
