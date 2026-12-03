class Solution:
    def maxValue(self, n: int, index: int, maxSum: int) -> int:
        def side_sum(length: int, value: int) -> int:
            if value > length:
                return length * value - length * (length + 1) // 2
            return value * (value - 1) // 2 + length - value + 1

        def total(value: int) -> int:
            left = side_sum(index, value)
            right = side_sum(n - index - 1, value)
            return value + left + right

        low, high = 1, maxSum
        while low < high:
            mid = (low + high + 1) // 2
            if total(mid) <= maxSum:
                low = mid
            else:
                high = mid - 1
        return low
