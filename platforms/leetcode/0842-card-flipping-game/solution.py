class Solution:
    def flipgame(self, fronts: list[int], backs: list[int]) -> int:
        same = set()
        for front, back in zip(fronts, backs):
            if front == back:
                same.add(front)
        good = [num for num in set(fronts) | set(backs) if num not in same]
        return min(good) if good else 0

