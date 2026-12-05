class Solution:
    def maxProduct(self, nums: list[int]) -> int:
        if not nums:
            return 0
        
        # Initialize the global result, max, and min trackers with the first element
        max_so_far = nums[0]
        min_so_far = nums[0]
        result = nums[0]
        
        for i in range(1, len(nums)):
            curr = nums[i]
            
            # Keep a temporary variable for max_so_far because we will update it 
            # and still need the old value to calculate min_so_far
            temp_max = max(curr, max_so_far * curr, min_so_far * curr)
            min_so_far = min(curr, max_so_far * curr, min_so_far * curr)
            
            # Update max_so_far
            max_so_far = temp_max
            
            # Update the global maximum product found so far
            result = max(result, max_so_far)
            
        return result
