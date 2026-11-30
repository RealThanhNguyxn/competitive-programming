# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def widthOfBinaryTree(self, root: TreeNode | None) -> int:
        from collections import deque
        max_width = 0
        queue = deque([(root, 0)])
        while queue:
            first = queue[0][1]
            last = queue[-1][1]
            max_width = max(max_width, last - first + 1)
            for _ in range(len(queue)):
                node, pos = queue.popleft()
                pos -= first
                if node.left is not None:
                    queue.append((node.left, 2 * pos + 1))
                if node.right is not None:
                    queue.append((node.right, 2 * pos + 2))
        return max_width
