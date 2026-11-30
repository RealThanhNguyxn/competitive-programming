class Solution:
    def findAndReplacePattern(self, words: list[str], pattern: str) -> list[str]:
        def matches(word):
            pattern_to_word = {}
            word_to_pattern = {}
            for p, w in zip(pattern, word):
                if pattern_to_word.get(p, w) != w:
                    return False
                if word_to_pattern.get(w, p) != p:
                    return False
                pattern_to_word[p] = w
                word_to_pattern[w] = p
            return True
        return [word for word in words if matches(word)]

