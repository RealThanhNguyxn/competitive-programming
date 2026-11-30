from collections import Counter


class Solution:
    def rearrangeBarcodes(self, barcodes: list[int]) -> list[int]:
        ordered = []
        for value, count in Counter(barcodes).most_common():
            ordered.extend([value] * count)
        result = [0] * len(barcodes)
        i = 0
        for value in ordered:
            result[i] = value
            i += 2
            if i >= len(barcodes):
                i = 1
        return result

