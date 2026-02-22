class Solution:
    def maxProduct(self, nums: List[int]) -> int:
        k = int(math.log2(max(nums)))+1
        val = 1<<(k)
        
        dp = [0]*(val)
        for i in nums:
            dp[i] = i
        
        for i in range(val):
            if dp[i]:
                continue
            for j in range(k):
                if i&(1<<j):
                    if dp[i ^ (1 << j)] > dp[i]:
                        dp[i] = dp[i ^ (1 << j)]
                    # dp[i] = max(dp[i], dp[i^(1<<j)])
        
        ans = 0
        for i in nums:
            ans = max(ans, i*dp[i^(val-1)])
        return ans
