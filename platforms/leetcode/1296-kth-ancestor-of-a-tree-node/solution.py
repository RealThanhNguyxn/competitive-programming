class TreeAncestor:

    def __init__(self, n: int, parent: list[int]):
        self.log = 16
        self.up = [[-1] * n for _ in range(self.log)]
        self.up[0] = parent[:]
        for j in range(1, self.log):
            for i in range(n):
                prev = self.up[j - 1][i]
                if prev != -1:
                    self.up[j][i] = self.up[j - 1][prev]

    def getKthAncestor(self, node: int, k: int) -> int:
        bit = 0
        while k > 0 and node != -1:
            if k & 1:
                node = self.up[bit][node]
            k >>= 1
            bit += 1
        return node

