import heapq


class Solution:
    def scheduleCourse(self, courses: List[List[int]]) -> int:
        courses.sort(key=lambda c: c[1])
        heap = []
        total = 0
        for duration, lastDay in courses:
            total += duration
            heapq.heappush(heap, -duration)
            if total > lastDay:
                total += heapq.heappop(heap)
        return len(heap)
