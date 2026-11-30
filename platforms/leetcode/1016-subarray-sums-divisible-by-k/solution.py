class Solution:
    def subarraysDivByK(self, nums: list[int], k: int) -> int:
        counts = {0: 1}
        prefix = 0
        total = 0
        for num in nums:
            prefix = (prefix + num) % k
            total += counts.get(prefix, 0)
            counts[prefix] = counts.get(prefix, 0) + 1
        return total

