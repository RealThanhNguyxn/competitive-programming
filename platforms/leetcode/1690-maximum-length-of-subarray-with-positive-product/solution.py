class Solution:
    def getMaxLen(self, nums: list[int]) -> int:
        answer = 0
        start = 0
        first_negative = -1
        last_negative = -1
        negatives = 0
        for i, num in enumerate(nums):
            if num == 0:
                start = i + 1
                first_negative = -1
                last_negative = -1
                negatives = 0
            else:
                if num < 0:
                    negatives += 1
                    if first_negative == -1:
                        first_negative = i
                    last_negative = i
                if negatives % 2 == 0:
                    answer = max(answer, i - start + 1)
                else:
                    answer = max(answer, i - first_negative, last_negative - start)
        return answer

