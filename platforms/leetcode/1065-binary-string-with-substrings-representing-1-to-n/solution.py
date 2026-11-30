class Solution:
    def queryString(self, s: str, n: int) -> bool:
        seen = set()
        length = len(s)
        for i in range(length):
            if s[i] == '0':
                continue
            value = 0
            for j in range(i, min(length, i + 30)):
                value = value * 2 + int(s[j])
                if value > n:
                    break
                seen.add(value)
        return all(k in seen for k in range(1, n + 1))

