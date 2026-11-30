class Solution:
    def findKthNumber(self, m: int, n: int, k: int) -> int:
        left = 1
        right = m * n
        while left < right:
            mid = (left + right) // 2
            count = 0
            for i in range(1, m + 1):
                count += min(n, mid // i)
            if count >= k:
                right = mid
            else:
                left = mid + 1
        return left
