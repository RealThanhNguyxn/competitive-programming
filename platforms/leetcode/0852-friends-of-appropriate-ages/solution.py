class Solution:
    def numFriendRequests(self, ages: list[int]) -> int:
        counts = [0] * 121
        for age in ages:
            counts[age] += 1
        prefix = [0] * 122
        for age in range(1, 121):
            prefix[age] = prefix[age - 1] + counts[age]
        total = 0
        for age in range(1, 121):
            if counts[age] == 0:
                continue
            valid = prefix[age] - prefix[age // 2 + 7]
            total += counts[age] * max(valid - 1, 0)
        return total

