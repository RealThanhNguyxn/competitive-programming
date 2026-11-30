from functools import lru_cache


class Solution:
    def removeBoxes(self, boxes: list[int]) -> int:
        groups = []
        for color in boxes:
            if groups and groups[-1][0] == color:
                groups[-1][1] += 1
            else:
                groups.append([color, 1])

        @lru_cache(maxsize=None)
        def best(i, j, extra):
            if i > j:
                return 0
            color, count = groups[i]
            score = (count + extra) * (count + extra) + best(i + 1, j, 0)
            for m in range(i + 1, j + 1):
                if groups[m][0] == color:
                    score = max(score, best(i + 1, m - 1, 0) + best(m, j, count + extra))
            return score

        return best(0, len(groups) - 1, 0)
