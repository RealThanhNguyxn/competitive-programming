class Solution:
    def findWords(self, words: list[str]) -> list[str]:
        rows = ["qwertyuiop", "asdfghjkl", "zxcvbnm"]
        row_of = {}
        for i, row in enumerate(rows):
            for char in row:
                row_of[char] = i

        result = []
        for word in words:
            first = row_of[word[0].lower()]
            if all(row_of[char.lower()] == first for char in word):
                result.append(word)

        return result
