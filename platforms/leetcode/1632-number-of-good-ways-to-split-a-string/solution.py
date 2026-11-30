class Solution:
    def numSplits(self, s: str) -> int:
        right = [0] * 26
        for ch in s:
            right[ord(ch) - 97] += 1
        right_distinct = sum(1 for count in right if count > 0)
        left = [0] * 26
        left_distinct = 0
        answer = 0
        for i in range(len(s) - 1):
            index = ord(s[i]) - 97
            if left[index] == 0:
                left_distinct += 1
            left[index] += 1
            right[index] -= 1
            if right[index] == 0:
                right_distinct -= 1
            if left_distinct == right_distinct:
                answer += 1
        return answer

