import sys
from collections import defaultdict
from typing import List

# Increase recursion depth for deep trees
sys.setrecursionlimit(200000)

class Solution:
    def minEdgeReversals(self, n: int, edges: List[List[int]]) -> List[int]:
        # Build the graph
        # adj[u] will contain pairs of (neighbor, reversal_cost)
        adj = defaultdict(list)
        for u, v in edges:
            adj[u].append((v, 0))  # Forward edge: 0 reversals needed
            adj[v].append((u, 1))  # Backward edge: 1 reversal needed
            
        ans = [0] * n
        
        # Step 1: Calculate the total reversals if the root is 0
        def dfs1(node: int, parent: int) -> int:
            reversals = 0
            for neighbor, cost in adj[node]:
                if neighbor != parent:
                    reversals += cost + dfs1(neighbor, node)
            return reversals
            
        ans[0] = dfs1(0, -1)
        
        # Step 2: Re-root DP to calculate answers for all other nodes
        def dfs2(node: int, parent: int):
            for neighbor, cost in adj[node]:
                if neighbor != parent:
                    # If cost was 0 (u->v), going v->u adds 1 reversal (+1)
                    # If cost was 1 (v->u), going v->u removes 1 reversal (-1)
                    ans[neighbor] = ans[node] + (1 if cost == 0 else -1)
                    
                    # Recursively re-root to the neighbor
                    dfs2(neighbor, node)
                    
        dfs2(0, -1)
        
        return ans
