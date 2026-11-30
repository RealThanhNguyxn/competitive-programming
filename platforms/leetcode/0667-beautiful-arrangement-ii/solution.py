class Solution:
    def constructArray(self, n: int, k: int) -> list[int]:
        result = []
        low = 1
        high = k + 1
        for _ in range(k + 1):
            if len(result) % 2 == 0:
                result.append(low)
                low += 1
            else:
                result.append(high)
                high -= 1
        result.extend(range(k + 2, n + 1))
        return result
