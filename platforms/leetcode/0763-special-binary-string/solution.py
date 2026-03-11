class Solution:
    def makeLargestSpecial(self, s: str) -> str:
        if not s:
            return ""

        parts = []
        balance = 0
        start = 0

        for i, ch in enumerate(s):
            balance += 1 if ch == '1' else -1

            # found one top-level special substring
            if balance == 0:
                inner = self.makeLargestSpecial(s[start + 1:i])
                parts.append("1" + inner + "0")
                start = i + 1

        parts.sort(reverse=True)
        return "".join(parts)
