class Solution:
    def wordSubsets(self, words1: list[str], words2: list[str]) -> list[str]:
        required = Counter()
        for word in words2:
            for letter, count in Counter(word).items():
                required[letter] = max(required[letter], count)
        return [word for word in words1 if Counter(word) >= required]

