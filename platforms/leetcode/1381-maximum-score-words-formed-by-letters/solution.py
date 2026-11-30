from collections import Counter


class Solution:
    def maxScoreWords(self, words: list[str], letters: list[str], score: list[int]) -> int:
        available = Counter(letters)
        word_counts = [Counter(word) for word in words]
        word_scores = []
        for counts in word_counts:
            total = 0
            for ch, cnt in counts.items():
                total += cnt * score[ord(ch) - 97]
            word_scores.append(total)
        best = 0

        def dfs(index, total):
            nonlocal best
            if total > best:
                best = total
            for j in range(index, len(words)):
                counts = word_counts[j]
                if all(available[ch] >= cnt for ch, cnt in counts.items()):
                    for ch, cnt in counts.items():
                        available[ch] -= cnt
                    dfs(j + 1, total + word_scores[j])
                    for ch, cnt in counts.items():
                        available[ch] += cnt

        dfs(0, 0)
        return best
