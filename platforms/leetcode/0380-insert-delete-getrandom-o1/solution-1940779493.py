import random

class RandomizedSet:

    def __init__(self):
        self.vals = []
        self.pos = {}   # value -> index in self.vals

    def insert(self, val: int) -> bool:
        if val in self.pos:
            return False

        self.pos[val] = len(self.vals)
        self.vals.append(val)
        return True

    def remove(self, val: int) -> bool:
        if val not in self.pos:
            return False

        idx = self.pos[val]
        last_val = self.vals[-1]

        # Move last element into idx
        self.vals[idx] = last_val
        self.pos[last_val] = idx

        # Remove last slot
        self.vals.pop()
        del self.pos[val]

        return True

    def getRandom(self) -> int:
        return random.choice(self.vals)
