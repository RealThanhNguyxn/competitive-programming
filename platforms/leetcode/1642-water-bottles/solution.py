class Solution:
    def numWaterBottles(self, numBottles: int, numExchange: int) -> int:
        total = numBottles
        empty = numBottles
        while empty >= numExchange:
            exchanged = empty // numExchange
            total += exchanged
            empty = empty % numExchange + exchanged
        return total

