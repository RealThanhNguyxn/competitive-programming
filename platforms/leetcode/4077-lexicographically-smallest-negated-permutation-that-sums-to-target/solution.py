class Solution:
    def lexSmallestNegatedPerm(self, n: int, target: int) -> List[int]:
        
        sm = n * (n + 1) // 2
        if sm %2 != target %2 or abs(target) > sm: return []
        arr = []

        for num in range(n, 0, -1):
            if target <= num * (num - 3) // 2: num*= -1  # alg test
            arr.append(num)
            target-= num
            
        arr.sort()        
        return arr
