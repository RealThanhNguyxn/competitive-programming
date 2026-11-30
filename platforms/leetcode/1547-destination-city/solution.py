class Solution:
    def destCity(self, paths: list[list[str]]) -> str:
        starts = {a for a, b in paths}
        for a, b in paths:
            if b not in starts:
                return b
        return ""
