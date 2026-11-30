import math


class Solution:
    def distributeCandies(self, candies: int, num_people: int) -> list[int]:
        n = num_people
        gifts = (math.isqrt(8 * candies + 1) - 1) // 2
        rounds, extra = divmod(gifts, n)
        answer = [rounds * (i + 1) + n * rounds * (rounds - 1) // 2 for i in range(n)]
        for i in range(extra):
            answer[i] += rounds * n + i + 1
        remaining = candies - gifts * (gifts + 1) // 2
        if remaining > 0:
            answer[extra] += remaining
        return answer

