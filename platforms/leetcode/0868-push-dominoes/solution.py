class Solution:
    def pushDominoes(self, dominoes: str) -> str:
        n = len(dominoes)
        force = [0] * n
        current = 0
        for i in range(n):
            if dominoes[i] == "R":
                current = n
            elif dominoes[i] == "L":
                current = 0
            else:
                current = max(current - 1, 0)
            force[i] += current
        current = 0
        for i in range(n - 1, -1, -1):
            if dominoes[i] == "L":
                current = n
            elif dominoes[i] == "R":
                current = 0
            else:
                current = max(current - 1, 0)
            force[i] -= current
        return "".join("R" if value > 0 else "L" if value < 0 else "." for value in force)

