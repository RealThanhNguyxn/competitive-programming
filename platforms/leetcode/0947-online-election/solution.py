from bisect import bisect_right


class TopVotedCandidate:
    def __init__(self, persons: list[int], times: list[int]):
        self.times = times
        self.leaders = []
        counts = {}
        leader = -1
        for person in persons:
            counts[person] = counts.get(person, 0) + 1
            if leader == -1 or counts[person] >= counts[leader]:
                leader = person
            self.leaders.append(leader)

    def q(self, t: int) -> int:
        index = bisect_right(self.times, t) - 1
        return self.leaders[index]

