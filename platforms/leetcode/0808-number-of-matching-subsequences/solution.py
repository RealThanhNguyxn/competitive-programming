from collections import defaultdict


class Solution:
    def numMatchingSubseq(self, s: str, words: list[str]) -> int:
        waiting = defaultdict(list)
        for word in words:
            iterator = iter(word)
            waiting[next(iterator)].append(iterator)
        count = 0
        for char in s:
            for iterator in waiting.pop(char, []):
                following = next(iterator, None)
                if following is None:
                    count += 1
                else:
                    waiting[following].append(iterator)
        return count

