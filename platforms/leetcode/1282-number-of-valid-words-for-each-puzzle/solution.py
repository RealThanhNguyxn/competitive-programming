from collections import Counter


class Solution:
    def findNumOfValidWords(self, words: list[str], puzzles: list[str]) -> list[int]:
        counts = Counter()
        for word in words:
            mask = 0
            for ch in word:
                mask |= 1 << (ord(ch) - 97)
            counts[mask] += 1
        answer = []
        for puzzle in puzzles:
            puzzle_mask = 0
            for ch in puzzle:
                puzzle_mask |= 1 << (ord(ch) - 97)
            first = 1 << (ord(puzzle[0]) - 97)
            total = 0
            submask = puzzle_mask
            while submask:
                if submask & first:
                    total += counts[submask]
                submask = (submask - 1) & puzzle_mask
            answer.append(total)
        return answer

