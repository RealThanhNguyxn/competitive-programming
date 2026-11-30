class Solution:
    def findReplaceString(self, s: str, indices: list[int], sources: list[str], targets: list[str]) -> str:
        replace = {}
        for index, source, target in zip(indices, sources, targets):
            if s[index:index + len(source)] == source:
                replace[index] = (len(source), target)
        result = []
        i = 0
        while i < len(s):
            if i in replace:
                length, target = replace[i]
                result.append(target)
                i += length
            else:
                result.append(s[i])
                i += 1
        return "".join(result)

