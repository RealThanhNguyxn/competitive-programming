from typing import List

class DSU:
    def __init__(self, n: int):
        self.parent = list(range(n))
        
    def find(self, i: int) -> int:
        if self.parent[i] == i:
            return i
        self.parent[i] = self.find(self.parent[i])  # Path compression
        return self.parent[i]
        
    def union(self, i: int, j: int):
        root_i = self.find(i)
        root_j = self.find(j)
        if root_i != root_j:
            self.parent[root_i] = root_j

class Solution:
    def gcdSort(self, nums: List[int]) -> bool:
        max_val = max(nums)
        dsu = DSU(max_val + 1)
        
        # Sieve to find the Smallest Prime Factor (SPF) for each number
        spf = list(range(max_val + 1))
        for i in range(2, int(max_val**0.5) + 1):
            if spf[i] == i:
                for j in range(i * i, max_val + 1, i):
                    if spf[j] == j:
                        spf[j] = i
                        
        # Connect each number to its prime factors
        for num in nums:
            curr = num
            while curr > 1:
                prime_factor = spf[curr]
                dsu.union(num, prime_factor)
                while curr % prime_factor == 0:
                    curr //= prime_factor
                    
        # Check if misplaced elements belong to the same component
        sorted_nums = sorted(nums)
        for i in range(len(nums)):
            if nums[i] != sorted_nums[i]:
                if dsu.find(nums[i]) != dsu.find(sorted_nums[i]):
                    return False
                    
        return True
