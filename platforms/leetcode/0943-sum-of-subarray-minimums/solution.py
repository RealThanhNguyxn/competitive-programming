class Solution:
    def sumSubarrayMins(self, arr: list[int]) -> int:
        mod = 10 ** 9 + 7
        stack = []
        total = 0
        dp = [0] * len(arr)
        for i, value in enumerate(arr):
            while stack and arr[stack[-1]] > value:
                stack.pop()
            prev = stack[-1] if stack else -1
            dp[i] = value * (i - prev)
            if prev >= 0:
                dp[i] += dp[prev]
            dp[i] %= mod
            total = (total + dp[i]) % mod
            stack.append(i)
        return total

