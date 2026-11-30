class Solution:
    def decrypt(self, code: list[int], k: int) -> list[int]:
        n = len(code)
        if k == 0:
            return [0] * n
        extended = code + code
        prefix = [0]
        for value in extended:
            prefix.append(prefix[-1] + value)
        result = []
        if k > 0:
            for i in range(n):
                result.append(prefix[i + k + 1] - prefix[i + 1])
        else:
            for i in range(n):
                result.append(prefix[i + n] - prefix[i + n + k])
        return result
