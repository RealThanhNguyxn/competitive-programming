from bisect import bisect_left
from collections import deque


class Solution:
    def minInteger(self, num: str, k: int) -> str:
        n = len(num)
        remaining = list(range(n))
        positions = [deque() for _ in range(10)]
        for i, ch in enumerate(num):
            positions[int(ch)].append(i)
        answer = []
        for _ in range(n):
            for d in range(10):
                if positions[d]:
                    pos = positions[d][0]
                    index = bisect_left(remaining, pos)
                    if index <= k:
                        k -= index
                        remaining.pop(index)
                        positions[d].popleft()
                        answer.append(str(d))
                        break
        return "".join(answer)

