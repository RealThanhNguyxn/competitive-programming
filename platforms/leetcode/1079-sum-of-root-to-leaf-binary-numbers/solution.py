class Solution:
    def sumRootToLeaf(self, root: Optional[TreeNode]) -> int:
        total = 0
        stack = [(root, 0)]
        while stack:
            node, curr = stack.pop()
            if node:
                curr = (curr << 1) | node.val
                if not node.left and not node.right:
                    total += curr
                else:
                    stack.append((node.left, curr))
                    stack.append((node.right, curr))
        return total
