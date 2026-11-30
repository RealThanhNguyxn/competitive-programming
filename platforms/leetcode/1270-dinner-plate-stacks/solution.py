import heapq


class DinnerPlates:
    def __init__(self, capacity: int):
        self.capacity = capacity
        self.stacks = []
        self.available = []

    def push(self, val: int) -> None:
        while self.available and (
            self.available[0] >= len(self.stacks)
            or len(self.stacks[self.available[0]]) == self.capacity
        ):
            heapq.heappop(self.available)
        if not self.available:
            self.stacks.append([])
            index = len(self.stacks) - 1
        else:
            index = heapq.heappop(self.available)
        self.stacks[index].append(val)
        if len(self.stacks[index]) < self.capacity:
            heapq.heappush(self.available, index)

    def pop(self) -> int:
        while self.stacks and not self.stacks[-1]:
            self.stacks.pop()
        if not self.stacks:
            return -1
        return self._pop_at(len(self.stacks) - 1)

    def popAtStack(self, index: int) -> int:
        if index >= len(self.stacks) or not self.stacks[index]:
            return -1
        return self._pop_at(index)

    def _pop_at(self, index):
        value = self.stacks[index].pop()
        heapq.heappush(self.available, index)
        return value

