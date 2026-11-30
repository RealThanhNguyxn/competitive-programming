class Solution:
    def numComponents(self, head: ListNode | None, nums: list[int]) -> int:
        in_nums = set(nums)
        count = 0
        node = head
        while node is not None:
            if node.val in in_nums and (node.next is None or node.next.val not in in_nums):
                count += 1
            node = node.next
        return count

