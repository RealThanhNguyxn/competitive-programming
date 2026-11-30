import heapq


class Solution:
    def maxPerformance(self, n: int, speed: list[int], efficiency: list[int], k: int) -> int:
        engineers = sorted(zip(efficiency, speed), reverse=True)
        heap = []
        total = 0
        best = 0
        for eff, sp in engineers:
            heapq.heappush(heap, sp)
            total += sp
            if len(heap) > k:
                total -= heapq.heappop(heap)
            best = max(best, total * eff)
        return best % (10 ** 9 + 7)
