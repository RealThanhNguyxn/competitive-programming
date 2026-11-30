class Solution:
    def getSmallestString(self, n: int, k: int) -> str:
        chars = ["a"] * n
        remaining = k - n
        i = n - 1
        while remaining > 0:
            add = min(25, remaining)
            chars[i] = chr(ord("a") + add)
            remaining -= add
            i -= 1
        return "".join(chars)
