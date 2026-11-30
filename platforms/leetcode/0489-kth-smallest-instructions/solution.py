import math


class Solution:
    def kthSmallestPath(self, destination: list[int], k: int) -> str:
        rows, cols = destination
        result = []
        while cols > 0 or rows > 0:
            if cols > 0:
                count = math.comb(cols - 1 + rows, rows)
                if k <= count:
                    result.append("H")
                    cols -= 1
                    continue
                k -= count
            result.append("V")
            rows -= 1
        return "".join(result)
