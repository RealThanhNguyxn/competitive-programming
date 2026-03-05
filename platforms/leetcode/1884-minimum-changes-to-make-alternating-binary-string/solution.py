class Solution:
    def minOperations(self, s: str) -> int:
        count = 0
        n = len(s)
        
        for i, char in enumerate(s):
            if int(char) != (i % 2):
                count += 1
                
        return min(count, n - count)
