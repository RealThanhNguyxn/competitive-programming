class Solution:
    def productExceptSelf(self, nums: list[int]) -> list[int]:
        n = len(nums)
        answer = [1] * n
        
        # Calculate prefix products and store them in 'answer'
        # answer[i] will contain the product of all elements to the left of i
        prefix = 1
        for i in range(n):
            answer[i] = prefix
            prefix *= nums[i]
            
        # Calculate postfix products on the fly and multiply with 'answer'
        # postfix will keep track of the product of all elements to the right of i
        postfix = 1
        for i in range(n - 1, -1, -1):
            answer[i] *= postfix
            postfix *= nums[i]
            
        return answer
