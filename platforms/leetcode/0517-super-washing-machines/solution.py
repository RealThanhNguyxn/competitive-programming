class Solution:
    def findMinMoves(self, machines: list[int]) -> int:
        total = sum(machines)
        n = len(machines)
        if total % n != 0:
            return -1
        target = total // n

        moves = 0
        flow = 0

        for dresses in machines:
            balance = dresses - target
            flow += balance
            moves = max(moves, abs(flow), balance)

        return moves
