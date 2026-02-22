class Solution:
    def minimumOperationsToMakeKPeriodic(self, word: str, k: int) -> int:
        n = len(word)
        freq = {}

        for i in range(0, n, k):
            val = word[i:i+k]
            if not val in freq:
                freq[val] = 1
            else:
                freq[val] += 1
            
        res = max(freq.values())
        return (n//k) - res
