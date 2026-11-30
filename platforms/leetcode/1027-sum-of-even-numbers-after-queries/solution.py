class Solution:
    def sumEvenAfterQueries(self, nums: list[int], queries: list[list[int]]) -> list[int]:
        total = sum(x for x in nums if x % 2 == 0)
        answer = []
        for val, index in queries:
            if nums[index] % 2 == 0:
                total -= nums[index]
            nums[index] += val
            if nums[index] % 2 == 0:
                total += nums[index]
            answer.append(total)
        return answer

