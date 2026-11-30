class Solution:
    def numTeams(self, rating: list[int]) -> int:
        total = 0
        n = len(rating)
        for j in range(1, n - 1):
            left_smaller = left_greater = 0
            for i in range(j):
                if rating[i] < rating[j]:
                    left_smaller += 1
                else:
                    left_greater += 1
            right_smaller = right_greater = 0
            for k in range(j + 1, n):
                if rating[k] < rating[j]:
                    right_smaller += 1
                else:
                    right_greater += 1
            total += left_smaller * right_greater + left_greater * right_smaller
        return total
