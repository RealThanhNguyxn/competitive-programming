class Solution:
    def canChoose(self, groups: List[List[int]], nums: List[int]) -> bool:
        pos = 0
        for group in groups:
            found = False
            while pos + len(group) <= len(nums):
                if nums[pos:pos + len(group)] == group:
                    pos += len(group)
                    found = True
                    break
                pos += 1
            if not found:
                return False
        return True
