class Solution:
    def maxDistance(self, A, B):
        res = i = 0
        for j, b in enumerate(B):
            while i < len(A) and A[i] > b:
                i += 1
            if i == len(A): break
            res = max(res, j - i)
        return res        
