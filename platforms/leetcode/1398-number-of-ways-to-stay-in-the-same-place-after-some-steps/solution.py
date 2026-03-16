class Solution:
    def numWays(self, steps: int, arrLen: int) -> int:
        MOD = 10**9 + 7
        
        # The furthest we can go and still return to 0 is steps // 2
        max_pos = min(steps // 2, arrLen - 1)
        
        # dp[i] represents the number of ways to be at index i
        dp = [0] * (max_pos + 1)
        dp[0] = 1  # Base case: 1 way to be at index 0 at step 0
        
        for _ in range(steps):
            next_dp = [0] * (max_pos + 1)
            
            for i in range(max_pos + 1):
                ans = dp[i]  # Stay in the same place
                
                if i > 0:
                    ans = (ans + dp[i - 1]) % MOD  # Came from the left
                if i < max_pos:
                    ans = (ans + dp[i + 1]) % MOD  # Came from the right
                    
                next_dp[i] = ans
                
            dp = next_dp
            
        return dp[0]
