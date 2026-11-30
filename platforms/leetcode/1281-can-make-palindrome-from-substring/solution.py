class Solution:
    def canMakePaliQueries(self, s: str, queries: list[list[int]]) -> list[bool]:
        prefix = [0] * (len(s) + 1)
        for i, ch in enumerate(s):
            prefix[i + 1] = prefix[i] ^ (1 << (ord(ch) - 97))
        answer = []
        for left, right, k in queries:
            mask = prefix[right + 1] ^ prefix[left]
            odds = bin(mask).count("1")
            answer.append(odds // 2 <= k)
        return answer

