class Solution:
    def fallingSquares(self, positions: list[list[int]]) -> list[int]:
        placed = []
        answer = []
        tallest = 0
        for left, side in positions:
            right = left + side
            base = 0
            for prev_left, prev_right, prev_top in placed:
                if left < prev_right and prev_left < right:
                    base = max(base, prev_top)
            top = base + side
            placed.append((left, right, top))
            tallest = max(tallest, top)
            answer.append(tallest)
        return answer

