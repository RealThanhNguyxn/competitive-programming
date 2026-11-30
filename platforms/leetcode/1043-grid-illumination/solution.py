from collections import Counter


class Solution:
    def gridIllumination(self, n: int, lamps: list[list[int]], queries: list[list[int]]) -> list[int]:
        lamps_on = set()
        rows = Counter()
        cols = Counter()
        diag = Counter()
        anti = Counter()
        for r, c in lamps:
            if (r, c) in lamps_on:
                continue
            lamps_on.add((r, c))
            rows[r] += 1
            cols[c] += 1
            diag[r + c] += 1
            anti[r - c] += 1
        answer = []
        for r, c in queries:
            if rows[r] or cols[c] or diag[r + c] or anti[r - c]:
                answer.append(1)
            else:
                answer.append(0)
            for dr in (-1, 0, 1):
                for dc in (-1, 0, 1):
                    nr, nc = r + dr, c + dc
                    if (nr, nc) in lamps_on:
                        lamps_on.remove((nr, nc))
                        rows[nr] -= 1
                        cols[nc] -= 1
                        diag[nr + nc] -= 1
                        anti[nr - nc] -= 1
        return answer

