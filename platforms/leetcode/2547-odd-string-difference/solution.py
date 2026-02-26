class Solution:
    def diffWord(self, word):
        result = []
        for i in range(1, len(word)):
            result.append(ord(word[i]) - ord(word[i-1]))
        return result   

    def oddString(self, words: List[str]) -> str:
        if len(words) == 2:
            return words[0]

        diffList = []

        for word in words:
            diffList.append(self.diffWord(word))

        if (diffList[0] != diffList[1]) and (diffList[1] == diffList[2]):
            return words[0]

        for i in range(1, len(diffList)):
            if diffList[i] != diffList[0]:
                return words[i]
