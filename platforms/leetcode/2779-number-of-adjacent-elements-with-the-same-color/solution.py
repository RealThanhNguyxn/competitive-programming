from typing import List

class Solution:
    def colorTheArray(self, n: int, queries: List[List[int]]) -> List[int]:
        colors = [0] * n
        same = 0
        ans = []

        for i, color in queries:
            old = colors[i]

            if old != 0:
                if i > 0 and colors[i - 1] == old:
                    same -= 1
                if i < n - 1 and colors[i + 1] == old:
                    same -= 1

            colors[i] = color

            if color != 0:
                if i > 0 and colors[i - 1] == color:
                    same += 1
                if i < n - 1 and colors[i + 1] == color:
                    same += 1

            ans.append(same)

        return ans
