class Solution:
    def minimumAddedInteger(self, nums1: List[int], nums2: List[int]) -> int:

        ctr2, mx = Counter(nums2), max(nums2)

        for n in nlargest(3, nums1):

            ctr1 = Counter(map(lambda x: x + mx - n, nums1 ))
            if ctr1 >= ctr2: return mx - n
