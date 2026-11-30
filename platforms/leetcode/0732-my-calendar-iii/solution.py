class MyCalendarThree:
    def __init__(self):
        self.timeline = {}

    def book(self, startTime: int, endTime: int) -> int:
        self.timeline[startTime] = self.timeline.get(startTime, 0) + 1
        self.timeline[endTime] = self.timeline.get(endTime, 0) - 1
        active = 0
        best = 0
        for time in sorted(self.timeline):
            active += self.timeline[time]
            best = max(best, active)
        return best

