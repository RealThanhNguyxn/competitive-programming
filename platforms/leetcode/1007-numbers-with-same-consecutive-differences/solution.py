class Solution:
    def numsSameConsecDiff(self, n: int, k: int) -> list[int]:
        result = []

        def build(num, remaining):
            if remaining == 0:
                result.append(num)
                return
            last = num % 10
            if last + k <= 9:
                build(num * 10 + last + k, remaining - 1)
            if k != 0 and last - k >= 0:
                build(num * 10 + last - k, remaining - 1)

        for first in range(1, 10):
            build(first, n - 1)
        return result

