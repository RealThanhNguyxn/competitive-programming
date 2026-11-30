class Solution:
    def duplicateZeros(self, arr: list[int]) -> None:
        zeros = arr.count(0)
        i = len(arr) - 1
        j = len(arr) - 1 + zeros
        while i >= 0:
            if 0 <= j < len(arr):
                arr[j] = arr[i]
            j -= 1
            if arr[i] == 0:
                if 0 <= j < len(arr):
                    arr[j] = 0
                j -= 1
            i -= 1

