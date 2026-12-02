class Solution:
    def maximumScore(self, nums: list[int], k: int) -> int:
        left = k
        right = k
        min_val = nums[k]
        best = nums[k]
        n = len(nums)
        while left > 0 or right < n - 1:
            if right == n - 1 or (left > 0 and nums[left - 1] > nums[right + 1]):
                left -= 1
                min_val = min(min_val, nums[left])
            else:
                right += 1
                min_val = min(min_val, nums[right])
            best = max(best, min_val * (right - left + 1))
        return best
