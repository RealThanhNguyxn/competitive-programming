class Solution:
    def findDifference(self, nums1: List[int], nums2: List[int]) -> List[List[int]]:
        # 1. Convert to sets to instantly remove duplicates and allow O(1) lookups
        set1 = set(nums1)
        set2 = set(nums2)

        answer1 = []
        answer2 = []

        # 2. Find numbers unique to nums1
        # Loop through the set to guarantee we only check distinct numbers
        for num in set1:
            if num not in set2:
                answer1.append(num)
        
        # 3. Find numbers unique to nums2
        for num in set2:
            if num not in set1:
                answer2.append(num)
            
        # 4. Return the answers wrapped in a single list
        return [answer1, answer2]
