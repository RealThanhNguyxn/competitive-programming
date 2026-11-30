class Solution:
    def minDiffInBST(self, root: TreeNode | None) -> int:
        best = float("inf")
        previous = None
        stack = []
        node = root
        while stack or node:
            while node:
                stack.append(node)
                node = node.left
            node = stack.pop()
            if previous is not None:
                best = min(best, node.val - previous)
            previous = node.val
            node = node.right
        return best

