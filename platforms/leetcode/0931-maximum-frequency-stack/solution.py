class FreqStack:
    def __init__(self):
        self.freq = {}
        self.stacks = {}
        self.max_freq = 0

    def push(self, val: int) -> None:
        freq = self.freq.get(val, 0) + 1
        self.freq[val] = freq
        if freq > self.max_freq:
            self.max_freq = freq
        self.stacks.setdefault(freq, []).append(val)

    def pop(self) -> int:
        val = self.stacks[self.max_freq].pop()
        self.freq[val] -= 1
        if not self.stacks[self.max_freq]:
            self.max_freq -= 1
        return val

