# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def findMode(self, root: TreeNode | None) -> list[int]:
        modes = []
        prev = None
        count = 0
        best = 0

        def visit(value):
            nonlocal prev, count, best
            if value == prev:
                count += 1
            else:
                prev = value
                count = 1
            if count > best:
                best = count
                modes.clear()
                modes.append(value)
            elif count == best:
                modes.append(value)

        def inorder(node):
            if not node:
                return
            inorder(node.left)
            visit(node.val)
            inorder(node.right)

        inorder(root)
        return modes
