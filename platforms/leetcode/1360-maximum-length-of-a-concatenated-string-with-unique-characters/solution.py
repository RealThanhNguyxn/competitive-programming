class Solution:
    def maxLength(self, arr: list[str]) -> int:
        masks = [0]
        for word in arr:
            mask = 0
            for ch in word:
                bit = 1 << (ord(ch) - 97)
                if mask & bit:
                    mask = -1
                    break
                mask |= bit
            if mask < 0:
                continue
            for base in list(masks):
                if base & mask == 0:
                    masks.append(base | mask)
        return max(bin(mask).count("1") for mask in masks)

