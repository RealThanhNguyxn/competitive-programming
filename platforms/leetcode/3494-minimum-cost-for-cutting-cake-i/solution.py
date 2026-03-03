class Solution:
    def minimumCost(self, m, n, h, v):
        return sum(h) + sum(v) + sum(map(min, product(h, v)))        
