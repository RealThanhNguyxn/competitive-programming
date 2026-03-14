class Solution:
    def minOperations(self, nums: List[int]) -> int:

        flip = 0
        ops = 0

        for x in nums:
            if(x ^ flip) == 0:
                ops += 1
                flip ^= 1
        
        return ops
        
