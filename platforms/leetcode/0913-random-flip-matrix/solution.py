import random


class Solution:

    def __init__(self, m: int, n: int):
        self.m = m
        self.n = n
        self.total = m * n
        self.remaining = self.total
        self.mapping = {}

    def flip(self) -> list[int]:
        index = random.randrange(self.remaining)
        self.remaining -= 1
        cell = self.mapping.get(index, index)
        last = self.mapping.get(self.remaining, self.remaining)
        self.mapping[index] = last
        return [cell // self.n, cell % self.n]

    def reset(self) -> None:
        self.remaining = self.total
        self.mapping.clear()
