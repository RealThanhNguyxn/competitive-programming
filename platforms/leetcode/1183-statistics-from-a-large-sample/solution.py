class Solution:
    def sampleStats(self, count: list[int]) -> list[float]:
        total = 0
        weighted = 0
        minimum = -1
        maximum = 0
        mode = 0
        mode_count = 0
        for k in range(256):
            c = count[k]
            if c == 0:
                continue
            if minimum < 0:
                minimum = k
            maximum = k
            total += c
            weighted += k * c
            if c > mode_count:
                mode_count = c
                mode = k
        first = (total - 1) // 2
        second = total // 2
        low = None
        high = None
        cumulative = 0
        for k in range(256):
            cumulative += count[k]
            if low is None and cumulative > first:
                low = k
            if high is None and cumulative > second:
                high = k
            if low is not None and high is not None:
                break
        median = (low + high) / 2
        mean = weighted / total
        return [float(minimum), float(maximum), mean, median, float(mode)]

