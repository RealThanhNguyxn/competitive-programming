class Solution:
    def numMovesStones(self, a: int, b: int, c: int) -> list[int]:
        x, y, z = sorted([a, b, c])
        if y - x == 1 and z - y == 1:
            return [0, 0]
        if y - x <= 2 or z - y <= 2:
            min_moves = 1
        else:
            min_moves = 2
        return [min_moves, z - x - 2]

