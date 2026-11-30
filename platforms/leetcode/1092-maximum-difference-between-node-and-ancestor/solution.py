class Solution:
    def maxAncestorDiff(self, root: TreeNode | None) -> int:
        best = 0

        def dfs(node, low, high):
            nonlocal best
            if not node:
                return
            best = max(best, abs(node.val - low), abs(node.val - high))
            low = min(low, node.val)
            high = max(high, node.val)
            dfs(node.left, low, high)
            dfs(node.right, low, high)

        dfs(root, root.val, root.val)
        return best

