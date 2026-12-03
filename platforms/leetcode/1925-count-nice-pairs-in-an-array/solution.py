class Solution:
    def countNicePairs(self, nums: list[int]) -> int:
        seen = {}
        pairs = 0
        for num in nums:
            key = num - int(str(num)[::-1])
            pairs += seen.get(key, 0)
            seen[key] = seen.get(key, 0) + 1
        return pairs % 1000000007
