class Solution:
    def bestRotation(self, nums: list[int]) -> int:
        n = len(nums)
        diff = [0] * (n + 1)
        score = 0
        for i, value in enumerate(nums):
            if value <= i:
                score += 1
            if value == 0:
                continue
            diff[max(0, i - value + 1)] -= 1
            diff[i + 1] += 1
            if value >= i + 2:
                diff[i + n - value + 1] -= 1
                diff[n] += 1
        best_k = 0
        best_score = score
        for k in range(1, n):
            score += diff[k]
            if score > best_score:
                best_score = score
                best_k = k
        return best_k

