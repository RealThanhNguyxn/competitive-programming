class Solution:
    def longestBeautifulSubstring(self, word: str) -> int:
        order = {'a': 0, 'e': 1, 'i': 2, 'o': 3, 'u': 4}
        best = 0
        run = 1
        distinct = 1
        for i in range(1, len(word)):
            if order[word[i]] < order[word[i - 1]]:
                run = 1
                distinct = 1
            else:
                run += 1
                if word[i] != word[i - 1]:
                    distinct += 1
            if distinct == 5:
                best = max(best, run)
        return best
