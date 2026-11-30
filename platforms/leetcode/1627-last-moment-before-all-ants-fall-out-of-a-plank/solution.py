class Solution:
    def getLastMoment(self, n: int, left: list[int], right: list[int]) -> int:
        answer = 0
        for position in left:
            answer = max(answer, position)
        for position in right:
            answer = max(answer, n - position)
        return answer

