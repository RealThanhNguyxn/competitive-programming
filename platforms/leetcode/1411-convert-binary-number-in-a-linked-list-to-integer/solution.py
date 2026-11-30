class Solution:
    def getDecimalValue(self, head: ListNode | None) -> int:
        result = 0
        node = head
        while node:
            result = result * 2 + node.val
            node = node.next
        return result
