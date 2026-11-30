class Solution:
    def findShortestSubArray(self, nums: list[int]) -> int:
        first = {}
        last = {}
        counts = {}
        for index, value in enumerate(nums):
            if value not in first:
                first[value] = index
            last[value] = index
            counts[value] = counts.get(value, 0) + 1
        degree = max(counts.values())
        return min(last[value] - first[value] + 1 for value, count in counts.items() if count == degree)

