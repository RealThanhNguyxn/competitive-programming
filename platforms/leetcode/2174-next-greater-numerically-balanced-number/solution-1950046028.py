class Solution:
    def nextBeautifulNumber(self, n: int) -> int:
        def is_balanced(num: int) -> bool:
            counts = [0] * 10
            
            # Count the frequency of each digit
            while num > 0:
                num, d = divmod(num, 10)
                if d == 0:
                    return False  # 0 cannot be part of a balanced number
                counts[d] += 1
                
            # Verify that every digit d appears exactly d times
            for i in range(1, 10):
                if counts[i] > 0 and counts[i] != i:
                    return False
                    
            return True

        # Start checking from strictly greater than n
        n += 1
        while not is_balanced(n):
            n += 1
            
        return n
