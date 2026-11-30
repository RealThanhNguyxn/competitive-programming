from collections import defaultdict


class MagicDictionary:
    def __init__(self):
        self.patterns = defaultdict(set)

    def buildDict(self, dictionary: list[str]) -> None:
        for word in dictionary:
            for i in range(len(word)):
                self.patterns[word[:i] + "*" + word[i + 1:]].add(word)

    def search(self, searchWord: str) -> bool:
        for i in range(len(searchWord)):
            words = self.patterns.get(searchWord[:i] + "*" + searchWord[i + 1:])
            if words and (len(words) > 1 or searchWord not in words):
                return True
        return False


# Your MagicDictionary object will be instantiated and called as such:
# obj = MagicDictionary()
# obj.buildDict(dictionary)
# param_2 = obj.search(searchWord)
