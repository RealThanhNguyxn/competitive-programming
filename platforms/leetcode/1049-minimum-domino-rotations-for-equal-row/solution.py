class Solution:
    def minDominoRotations(self, tops: list[int], bottoms: list[int]) -> int:
        def rotations(target):
            top_flips = 0
            bottom_flips = 0
            for t, b in zip(tops, bottoms):
                if t != target and b != target:
                    return -1
                if t != target:
                    top_flips += 1
                if b != target:
                    bottom_flips += 1
            return min(top_flips, bottom_flips)

        for target in (tops[0], bottoms[0]):
            result = rotations(target)
            if result != -1:
                return result
        return -1

