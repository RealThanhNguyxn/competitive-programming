class Solution:
    def removeZeroSumSublists(self, head: ListNode | None) -> ListNode | None:
        dummy = ListNode(0, head)
        prefix = 0
        last = {0: dummy}
        node = head
        while node:
            prefix += node.val
            last[prefix] = node
            node = node.next
        prefix = 0
        node = dummy
        while node:
            prefix += node.val
            node.next = last[prefix].next
            node = node.next
        return dummy.next

