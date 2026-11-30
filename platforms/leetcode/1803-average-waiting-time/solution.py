class Solution:
    def averageWaitingTime(self, customers: list[list[int]]) -> float:
        total_wait = 0
        free_at = 0
        for arrival, time in customers:
            free_at = max(free_at, arrival) + time
            total_wait += free_at - arrival
        return total_wait / len(customers)
