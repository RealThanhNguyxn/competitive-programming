class Solution:
    def reorderLogFiles(self, logs: list[str]) -> list[str]:
        def sort_key(log):
            identifier, rest = log.split(' ', 1)
            if rest[0].isalpha():
                return (0, rest, identifier)
            return (1,)
        return sorted(logs, key=sort_key)

