class Solution:
    def containsPattern(self, arr: list[int], m: int, k: int) -> bool:
        n = len(arr)
        for i in range(n - m * k + 1):
            if all(arr[i + j] == arr[i + j % m] for j in range(m * k)):
                return True
        return False

