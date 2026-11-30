class Solution:
    def slowestKey(self, releaseTimes: list[int], keysPressed: str) -> str:
        best_duration = releaseTimes[0]
        best_key = keysPressed[0]
        for i in range(1, len(releaseTimes)):
            duration = releaseTimes[i] - releaseTimes[i - 1]
            if duration > best_duration or (duration == best_duration and keysPressed[i] > best_key):
                best_duration = duration
                best_key = keysPressed[i]
        return best_key
