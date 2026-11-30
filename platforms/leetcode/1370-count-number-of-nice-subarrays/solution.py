class Solution:
    def numberOfSubarrays(self, nums: list[int], k: int) -> int:
        def at_most(limit):
            count = 0
            left = 0
            odds = 0
            for right, num in enumerate(nums):
                odds += num & 1
                while odds > limit:
                    odds -= nums[left] & 1
                    left += 1
                count += right - left + 1
            return count

        return at_most(k) - at_most(k - 1)
