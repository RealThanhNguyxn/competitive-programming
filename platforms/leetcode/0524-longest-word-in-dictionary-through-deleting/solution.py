class Solution:
    def findLongestWord(self, s: str, dictionary: list[str]) -> str:
        best = ""

        for word in dictionary:
            if self.is_subsequence(word, s):
                if len(word) > len(best) or (len(word) == len(best) and word < best):
                    best = word

        return best

    def is_subsequence(self, word: str, s: str) -> bool:
        i = 0
        for char in s:
            if i < len(word) and word[i] == char:
                i += 1
        return i == len(word)
