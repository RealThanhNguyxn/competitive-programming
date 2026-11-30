class Solution:
    def maxProfit(self, inventory: list[int], orders: int) -> int:
        mod = 10 ** 9 + 7
        inventory.sort(reverse=True)
        inventory.append(0)
        profit = 0
        for i in range(len(inventory) - 1):
            width = i + 1
            height = inventory[i] - inventory[i + 1]
            balls = width * height
            if orders >= balls:
                profit += width * (inventory[i] + inventory[i + 1] + 1) * height // 2
                orders -= balls
            else:
                full = orders // width
                rest = orders % width
                top = inventory[i]
                profit += width * (top + top - full + 1) * full // 2
                profit += rest * (top - full)
                break
        return profit % mod
