class Solution:
    def maxGCDScore(self, A: List[int], k: int) -> int:
        res = 0
        n = len(A)
        for i in range(n):
            a = A[i]
            count = 0
            min_pow = inf
            for j in range(i, n):
                a = gcd(a, A[j])
                low = A[j] & -A[j]
                if min_pow > low:
                    min_pow = low
                    count = 0
                if min_pow == low:
                    count += 1
                cur = a * (2 if count <= k else 1) * (j - i + 1)
                res = max(res, cur)
        return res        
