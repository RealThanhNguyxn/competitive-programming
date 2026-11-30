class Solution:
    def maxSizeSlices(self, slices: list[int]) -> int:
        n = len(slices) // 3
        return max(self._linear(slices[:-1], n), self._linear(slices[1:], n))

    def _linear(self, arr: list[int], k: int) -> int:
        prev = [0] * (k + 1)
        curr = [0] * (k + 1)
        for x in arr:
            nxt = [0] * (k + 1)
            for j in range(1, k + 1):
                nxt[j] = max(curr[j], prev[j - 1] + x)
            prev, curr = curr, nxt
        return curr[k]
