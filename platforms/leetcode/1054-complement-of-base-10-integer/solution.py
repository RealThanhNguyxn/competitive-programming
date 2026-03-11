class Solution:
    def bitwiseComplement(self, n: int) -> int:
        # Edge case: The complement of 0 is 1
        if n == 0: 
            return 1
        
        # 1. Determine how many bits n has
        # 2. Shift 1 left by that amount and subtract 1 to get a mask of 1s
        # Example: n=5 (3 bits). (1 << 3) is 1000 (8). 8 - 1 = 0111 (7).
        mask = (1 << n.bit_length()) - 1
        
        # 3. XOR n with the mask to flip all bits
        return n ^ mask
