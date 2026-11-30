from collections import Counter


class Solution:
    def shortestCompletingWord(self, licensePlate: str, words: list[str]) -> str:
        needed = Counter(char.lower() for char in licensePlate if char.isalpha())
        best = None
        for word in words:
            counts = Counter(word)
            if all(counts[letter] >= count for letter, count in needed.items()):
                if best is None or len(word) < len(best):
                    best = word
        return best

