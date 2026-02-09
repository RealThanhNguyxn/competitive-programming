class Solution:
    def maxScore(self, nums: List[int]) -> int:

        n, lcm_, gcd_ = len(nums), 1, 0
        ans = gcd(*nums) * lcm(*nums)

        pref_lcm = list(accumulate(nums[n-1:0:-1], lcm, initial = 1))[::-1]
        pref_gcd = list(accumulate(nums[n-1:0:-1], gcd, initial = 0))[::-1]

        for pref_lcm, pref_gcd, num in zip(pref_lcm, pref_gcd, nums):
            
            ans = max(ans, lcm(lcm_, pref_lcm) * gcd(gcd_, pref_gcd))
            lcm_, gcd_ = lcm(lcm_, num), gcd(gcd_, num)

        return ans
