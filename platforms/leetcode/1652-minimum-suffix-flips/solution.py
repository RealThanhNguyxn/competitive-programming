class Solution:
    def minFlips(self, target: str) -> int:
        flips = 0
        current = 0
        for ch in target:
            if int(ch) != current:
                flips += 1
                current ^= 1
        return flips

