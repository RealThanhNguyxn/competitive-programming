class Solution:
    def escapeGhosts(self, ghosts: List[List[int]], target: List[int]) -> bool:
        dist = abs(target[0]) + abs(target[1])
        for y, x in ghosts:
            if dist >= abs(target[0] - y) + abs(target[1] - x):
                return False

        return True
