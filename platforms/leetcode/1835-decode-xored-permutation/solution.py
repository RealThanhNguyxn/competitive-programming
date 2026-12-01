class Solution:
    def decode(self, encoded: list[int]) -> list[int]:
        n = len(encoded) + 1
        total = 0
        for num in range(1, n + 1):
            total ^= num
        rest = 0
        for i in range(1, len(encoded), 2):
            rest ^= encoded[i]
        perm = [total ^ rest]
        for value in encoded:
            perm.append(perm[-1] ^ value)
        return perm
