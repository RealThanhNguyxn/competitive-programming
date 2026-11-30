class Solution:
    def reorderedPowerOf2(self, n: int) -> bool:
        signature = sorted(str(n))
        for k in range(31):
            if sorted(str(1 << k)) == signature:
                return True
        return False

