class Solution(object):
    def maxKDistinct(self, nums, k):
        slist = list(set(nums)) 
        slist.sort(reverse=True)
        return slist[:k]
