from typing import List

class Solution:
    def rearrangeArray(self, nums: List[int]) -> List[int]:
        # Pre-allocate the result array to avoid dynamic resizing overhead
        ans = [0] * len(nums)
        
        # Pointers for the next available even (positive) and odd (negative) indices
        pos_idx, neg_idx = 0, 1
        
        for num in nums:
            if num > 0:
                ans[pos_idx] = num
                pos_idx += 2
            else:
                ans[neg_idx] = num
                neg_idx += 2
                
        return ans
