from collections import defaultdict


class Solution:
    def findDuplicate(self, paths: list[str]) -> list[list[str]]:
        groups = defaultdict(list)
        for info in paths:
            parts = info.split(" ")
            directory = parts[0]
            for file in parts[1:]:
                name, rest = file.split("(", 1)
                content = rest[:-1]
                groups[content].append(directory + "/" + name)
        return [group for group in groups.values() if len(group) > 1]
