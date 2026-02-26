import numpy as np

class Solution:
    def knightDialer(self, n: int) -> int:
        if n == 1: return 10
        MOD = 10**9 + 7

        # 1. Define the Adjacency Matrix in the State Space
        # A 10x10 matrix where M[i][j] = 1 if a knight can move from i to j.
        adj = [
            [4, 6], [6, 8], [7, 9], [4, 8], [0, 3, 9],
            [], [0, 1, 7], [2, 6], [1, 3], [2, 4]
        ]
        
        # Initialize the 'Normal' Transition Matrix
        M = np.zeros((10, 10), dtype=np.int64)
        for u, neighbors in enumerate(adj):
            for v in neighbors:
                M[u, v] = 1

        # 2. Vectorized Matrix Power (The 'Numpy' way)
        # Custom binary exponentiation to keep numbers within MOD
        def power_mod(matrix, exp):
            res = np.eye(10, dtype=np.object_) # Use object for large ints
            base = matrix.astype(np.object_)
            while exp > 0:
                if exp % 2 == 1:
                    res = (res @ base) % MOD
                base = (base @ base) % MOD
                exp //= 2
            return res

        # Calculate the transformation after n-1 jumps
        final_matrix = power_mod(M, n - 1)
        
        # 3. Sum the entire state space to get total valid phone numbers
        # Summing all entries in the final matrix gives total paths of length n
        return int(np.sum(final_matrix) % MOD)
            
        return total_ways
