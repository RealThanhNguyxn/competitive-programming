class Solution:
    def circularGameLosers(self, n: int, k: int) -> List[int]:
        seen = set()
        pos = 0
        step = 1
        while pos not in seen:
            seen.add(pos)
            pos = (pos + step * k) % n
            step += 1
        return [i + 1 for i in range(n) if i not in seen]
