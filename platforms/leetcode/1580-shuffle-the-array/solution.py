from typing import List

class Solution:
    def shuffle(self, nums: List[int], n: int) -> List[int]:
        return [v for i in range(n) for v in (nums[i], nums[i + n])]

