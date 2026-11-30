class Solution:
    def modifyString(self, s: str) -> str:
        chars = list(s)
        for i, ch in enumerate(chars):
            if ch == "?":
                for letter in "abc":
                    left = chars[i - 1] if i > 0 else ""
                    right = chars[i + 1] if i + 1 < len(chars) else ""
                    if letter != left and letter != right:
                        chars[i] = letter
                        break
        return "".join(chars)

