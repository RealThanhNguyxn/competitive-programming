class Solution:
    def smallestAbsent(self, nums: List[int]) -> int:
        avg = sum(nums)/len(nums)
        numset = set(nums)
        i = 1
        while True:
            if i>avg and i not in numset:
                return i
            i += 1
