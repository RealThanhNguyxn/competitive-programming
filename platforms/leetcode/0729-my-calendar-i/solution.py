from bisect import bisect_left


class MyCalendar:
    def __init__(self):
        self.starts = []
        self.events = []

    def book(self, startTime: int, endTime: int) -> bool:
        index = bisect_left(self.starts, startTime)
        if index > 0 and self.events[index - 1][1] > startTime:
            return False
        if index < len(self.events) and self.events[index][0] < endTime:
            return False
        self.starts.insert(index, startTime)
        self.events.insert(index, (startTime, endTime))
        return True

