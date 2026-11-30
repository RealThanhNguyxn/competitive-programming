class Solution:
    def removeComments(self, source: list[str]) -> list[str]:
        answer = []
        current = []
        in_block = False
        for line in source:
            index = 0
            while index < len(line):
                pair = line[index:index + 2]
                if not in_block and pair == "//":
                    break
                if not in_block and pair == "/*":
                    in_block = True
                    index += 2
                    continue
                if in_block and pair == "*/":
                    in_block = False
                    index += 2
                    continue
                if not in_block:
                    current.append(line[index])
                index += 1
            if not in_block and current:
                answer.append("".join(current))
                current = []
        return answer

