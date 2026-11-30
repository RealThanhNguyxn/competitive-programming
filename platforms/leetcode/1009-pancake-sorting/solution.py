class Solution:
    def pancakeSort(self, arr: list[int]) -> list[int]:
        flips = []

        def flip(k):
            arr[:k] = arr[:k][::-1]

        for size in range(len(arr), 0, -1):
            index = arr.index(size)
            if index == size - 1:
                continue
            if index != 0:
                flips.append(index + 1)
                flip(index + 1)
            flips.append(size)
            flip(size)
        return flips

