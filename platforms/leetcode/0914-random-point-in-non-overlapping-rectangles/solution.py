import bisect
import random


class Solution:

    def __init__(self, rects: list[list[int]]):
        self.rects = rects
        self.prefix = []
        total = 0
        for a, b, x, y in rects:
            total += (x - a + 1) * (y - b + 1)
            self.prefix.append(total)

    def pick(self) -> list[int]:
        target = random.randint(1, self.prefix[-1])
        index = bisect.bisect_left(self.prefix, target)
        a, b, x, y = self.rects[index]
        width = x - a + 1
        offset = target - (self.prefix[index - 1] if index > 0 else 0) - 1
        return [a + offset % width, b + offset // width]
