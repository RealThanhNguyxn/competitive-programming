class Solution:
    def largestNumber(self, cost: list[int], target: int) -> str:
        unreachable = -10 ** 9
        dp = [unreachable] * (target + 1)
        dp[0] = 0
        for total in range(1, target + 1):
            for digit in range(9):
                if cost[digit] <= total and dp[total - cost[digit]] != unreachable:
                    dp[total] = max(dp[total], dp[total - cost[digit]] + 1)
        if dp[target] == unreachable:
            return "0"
        answer = []
        remaining = target
        while remaining > 0:
            for digit in range(8, -1, -1):
                if cost[digit] <= remaining and dp[remaining - cost[digit]] == dp[remaining] - 1:
                    answer.append(str(digit + 1))
                    remaining -= cost[digit]
                    break
        return "".join(answer)

