class Solution(object):
    def arrayChange(self, nums, operations):
        """
        :type nums: List[int]
        :type operations: List[List[int]]
        :rtype: List[int]
        """
        val_to_idx = {val: i for i, val in enumerate(nums)}

        for old_val, new_val in operations:
            idx = val_to_idx[old_val]
            nums[idx] = new_val
            del val_to_idx[old_val]
            val_to_idx[new_val] = idx

        return nums
