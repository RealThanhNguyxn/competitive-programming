class Solution:
    def longestWPI(self, hours: list[int]) -> int:
        n = len(hours)
        prefix = [0] * (n + 1)
        for i, hours_worked in enumerate(hours):
            prefix[i + 1] = prefix[i] + (1 if hours_worked > 8 else -1)
        stack = []
        for i in range(n + 1):
            if not stack or prefix[i] < prefix[stack[-1]]:
                stack.append(i)
        answer = 0
        for j in range(n, -1, -1):
            while stack and prefix[stack[-1]] < prefix[j]:
                if stack[-1] < j:
                    answer = max(answer, j - stack[-1])
                stack.pop()
        return answer

