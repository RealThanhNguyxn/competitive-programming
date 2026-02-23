class Solution:
    def monotoneIncreasingDigits(self, n: int) -> int:
        arr = list(str(n))
        size = len(arr)
        index = -1
        for i in range(size-1):
            if arr[i] > arr[i+1]:
                index = i
                break

        while index > 0 and arr[index-1] >= arr[index]:  # While wrong
            index -= 1  # Find the index that breaks off from right to wrong

        arr[index] = str(int(arr[index]) - 1)
        for i in range(index+1, size):
            arr[i] = "9"

        return int("".join(arr)) if index != -1 else n
