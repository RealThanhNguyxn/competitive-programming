import heapq
from bisect import bisect_left, insort


class ExamRoom:
    def __init__(self, n: int):
        self.n = n
        self.occupied = []
        self.intervals = set()
        self.heap = []
        self._add_interval(-1, n)

    def _add_interval(self, left: int, right: int) -> None:
        if right - left <= 1:
            return
        if left == -1:
            seat, dist = 0, right
        elif right == self.n:
            seat, dist = self.n - 1, self.n - 1 - left
        else:
            seat, dist = (left + right) // 2, (right - left) // 2
        self.intervals.add((left, right))
        heapq.heappush(self.heap, (-dist, seat, left, right))

    def seat(self) -> int:
        while True:
            _, seat, left, right = heapq.heappop(self.heap)
            if (left, right) in self.intervals:
                break
        self.intervals.discard((left, right))
        insort(self.occupied, seat)
        self._add_interval(left, seat)
        self._add_interval(seat, right)
        return seat

    def leave(self, p: int) -> None:
        index = bisect_left(self.occupied, p)
        prev = self.occupied[index - 1] if index > 0 else -1
        following = self.occupied[index + 1] if index + 1 < len(self.occupied) else self.n
        self.intervals.discard((prev, p))
        self.intervals.discard((p, following))
        del self.occupied[index]
        self._add_interval(prev, following)

