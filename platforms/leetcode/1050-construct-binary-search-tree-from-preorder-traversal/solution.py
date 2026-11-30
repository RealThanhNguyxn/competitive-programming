class Solution:
    def bstFromPreorder(self, preorder: list[int]) -> TreeNode | None:
        index = 0

        def build(low, high):
            nonlocal index
            if index == len(preorder):
                return None
            val = preorder[index]
            if not (low < val < high):
                return None
            index += 1
            node = TreeNode(val)
            node.left = build(low, val)
            node.right = build(val, high)
            return node

        return build(float('-inf'), float('inf'))

