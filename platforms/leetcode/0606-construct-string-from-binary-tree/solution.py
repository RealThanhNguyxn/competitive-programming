# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def tree2str(self, root: Optional[TreeNode]) -> str:
        parts = []

        def build(node):
            if node is None:
                return
            parts.append(str(node.val))
            if node.left is None and node.right is None:
                return
            parts.append("(")
            build(node.left)
            parts.append(")")
            if node.right is not None:
                parts.append("(")
                build(node.right)
                parts.append(")")

        build(root)
        return "".join(parts)
