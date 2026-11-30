from collections import Counter


class Solution:
    def countCharacters(self, words: list[str], chars: str) -> int:
        available = Counter(chars)
        total = 0
        for word in words:
            needed = Counter(word)
            if all(needed[char] <= available[char] for char in needed):
                total += len(word)
        return total

