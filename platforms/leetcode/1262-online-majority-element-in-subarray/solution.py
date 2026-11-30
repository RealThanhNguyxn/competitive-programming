from bisect import bisect_left, bisect_right
from collections import defaultdict


class MajorityChecker:
    def __init__(self, arr: list[int]):
        self.arr = arr
        self.n = len(arr)
        self.positions = defaultdict(list)
        for i, value in enumerate(arr):
            self.positions[value].append(i)
        self.tree = [None] * (4 * self.n)
        self._build(1, 0, self.n - 1)

    def _build(self, node, left, right):
        if left == right:
            self.tree[node] = (self.arr[left], 1)
            return
        mid = (left + right) // 2
        self._build(node * 2, left, mid)
        self._build(node * 2 + 1, mid + 1, right)
        self.tree[node] = self._merge(self.tree[node * 2], self.tree[node * 2 + 1])

    @staticmethod
    def _merge(a, b):
        if a[0] == b[0]:
            return (a[0], a[1] + b[1])
        if a[1] > b[1]:
            return (a[0], a[1] - b[1])
        return (b[0], b[1] - a[1])

    def query(self, left: int, right: int, threshold: int) -> int:
        candidate, _ = self._query(1, 0, self.n - 1, left, right)
        count = bisect_right(self.positions[candidate], right) - bisect_left(self.positions[candidate], left)
        return candidate if count >= threshold else -1

    def _query(self, node, left, right, ql, qr):
        if ql <= left and right <= qr:
            return self.tree[node]
        mid = (left + right) // 2
        if qr <= mid:
            return self._query(node * 2, left, mid, ql, qr)
        if ql > mid:
            return self._query(node * 2 + 1, mid + 1, right, ql, qr)
        return self._merge(
            self._query(node * 2, left, mid, ql, qr),
            self._query(node * 2 + 1, mid + 1, right, ql, qr),
        )

