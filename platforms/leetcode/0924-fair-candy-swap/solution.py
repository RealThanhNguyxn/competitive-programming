class Solution:
    def fairCandySwap(self, aliceSizes: list[int], bobSizes: list[int]) -> list[int]:
        diff = (sum(bobSizes) - sum(aliceSizes)) // 2
        bob = set(bobSizes)
        for size in aliceSizes:
            if size + diff in bob:
                return [size, size + diff]
        return []

