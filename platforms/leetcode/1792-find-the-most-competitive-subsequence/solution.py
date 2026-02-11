class Solution(object):
    def mostCompetitive(self, nums, k):
        """
        :type nums: List[int]
        :type k: int
        :rtype: List[int]
        """
        stack = []
        n = len(nums)

        for i in range(n):
            while stack and nums[i] < stack[-1] and len(stack) + (n - i - 1) >= k:
                stack.pop()
            if len(stack) < k:
                stack.append(nums[i])
        
        return stack
