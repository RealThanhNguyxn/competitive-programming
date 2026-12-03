class Solution:
    def findingUsersActiveMinutes(self, logs: list[list[int]], k: int) -> list[int]:
        minutes = {}
        for user, time in logs:
            if user not in minutes:
                minutes[user] = set()
            minutes[user].add(time)
        answer = [0] * k
        for times in minutes.values():
            answer[len(times) - 1] += 1
        return answer
