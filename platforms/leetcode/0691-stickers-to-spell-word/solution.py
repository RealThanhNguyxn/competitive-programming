from functools import lru_cache


class Solution:
    def minStickers(self, stickers: list[str], target: str) -> int:
        counts_list = []
        seen = set()
        for sticker in stickers:
            counts = {}
            for letter in sticker:
                counts[letter] = counts.get(letter, 0) + 1
            key = tuple(sorted(counts.items()))
            if key in seen:
                continue
            seen.add(key)
            counts_list.append(counts)

        useful = []
        for counts in counts_list:
            dominated = False
            for other in counts_list:
                if other is counts:
                    continue
                if all(other.get(letter, 0) >= count for letter, count in counts.items()):
                    dominated = True
                    break
            if not dominated:
                useful.append(counts)

        available = set()
        for counts in useful:
            available.update(counts)
        if any(letter not in available for letter in target):
            return -1

        @lru_cache(maxsize=None)
        def search(remaining: str) -> int:
            if not remaining:
                return 0
            first = remaining[0]
            best = float("inf")
            for counts in useful:
                if first not in counts:
                    continue
                left = counts.copy()
                next_remaining = []
                for letter in remaining:
                    if left.get(letter, 0):
                        left[letter] -= 1
                    else:
                        next_remaining.append(letter)
                if len(next_remaining) == len(remaining):
                    continue
                result = search("".join(next_remaining))
                if result != float("inf"):
                    best = min(best, result + 1)
            return best

        answer = search(target)
        return -1 if answer == float("inf") else answer

