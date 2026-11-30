from collections import deque


class Solution:
    def deckRevealedIncreasing(self, deck: list[int]) -> list[int]:
        deck.sort()
        queue = deque()
        for card in reversed(deck):
            if queue:
                queue.appendleft(queue.pop())
            queue.appendleft(card)
        return list(queue)

