class Solution:
    def splitListToParts(self, head: ListNode | None, k: int) -> list[ListNode | None]:
        length = 0
        node = head
        while node:
            length += 1
            node = node.next
        base, extra = divmod(length, k)
        parts = []
        current = head
        for i in range(k):
            parts.append(current)
            size = base + (1 if i < extra else 0)
            for _ in range(size - 1):
                current = current.next
            if current:
                following = current.next
                current.next = None
                current = following
        return parts

