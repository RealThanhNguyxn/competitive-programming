class Solution:
    def longestSubstring(self, s: str, k: int) -> int:
        best = 0

        for target_unique in range(1, 27):
            counts = [0] * 26
            left = 0
            unique = 0
            at_least_k = 0

            for right, char in enumerate(s):
                index = ord(char) - ord('a')
                if counts[index] == 0:
                    unique += 1
                counts[index] += 1
                if counts[index] == k:
                    at_least_k += 1

                while unique > target_unique:
                    left_index = ord(s[left]) - ord('a')
                    if counts[left_index] == k:
                        at_least_k -= 1
                    counts[left_index] -= 1
                    if counts[left_index] == 0:
                        unique -= 1
                    left += 1

                if unique == target_unique and unique == at_least_k:
                    best = max(best, right - left + 1)

        return best
