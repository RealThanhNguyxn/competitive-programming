from collections import Counter


class Solution:
    def reorganizeString(self, s: str) -> str:
        counts = Counter(s)
        if max(counts.values()) > (len(s) + 1) // 2:
            return ""
        ordered = sorted(counts.items(), key=lambda item: -item[1])
        result = [""] * len(s)
        index = 0
        for letter, count in ordered:
            for _ in range(count):
                result[index] = letter
                index += 2
                if index >= len(s):
                    index = 1
        return "".join(result)

