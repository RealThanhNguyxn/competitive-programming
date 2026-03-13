class Solution:
    def buyChoco(self, prices: List[int], money: int) -> int:
        first_min_cost = min(prices)
        prices.remove(first_min_cost)
        second_min_cost = min(prices)
        
        leftover = money - (first_min_cost + second_min_cost)

        return leftover if leftover >= 0 else money
