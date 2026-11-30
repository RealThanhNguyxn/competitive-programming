class Solution:
    def maxAbsValExpr(self, arr1: list[int], arr2: list[int]) -> int:
        answer = 0
        for s1 in (1, -1):
            for s2 in (1, -1):
                for s3 in (1, -1):
                    low = float("inf")
                    high = float("-inf")
                    for i, (a, b) in enumerate(zip(arr1, arr2)):
                        value = s1 * a + s2 * b + s3 * i
                        low = min(low, value)
                        high = max(high, value)
                    answer = max(answer, high - low)
        return answer

