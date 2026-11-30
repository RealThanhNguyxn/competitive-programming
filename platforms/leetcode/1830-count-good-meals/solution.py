class Solution:
    def countPairs(self, deliciousness: list[int]) -> int:
        MOD = 10 ** 9 + 7
        counts = {}
        pairs = 0
        for value in deliciousness:
            for power in range(22):
                pairs += counts.get((1 << power) - value, 0)
            counts[value] = counts.get(value, 0) + 1
        return pairs % MOD
