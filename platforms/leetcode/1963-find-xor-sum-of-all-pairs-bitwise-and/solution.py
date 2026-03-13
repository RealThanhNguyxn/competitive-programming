class Solution:
    def getXORSum(self, A, B):
        return reduce(operator.xor, A) & reduce(operator.xor, B)        
