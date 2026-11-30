class Solution:
    def recoverFromPreorder(self, traversal: str) -> TreeNode | None:
        tokens = []
        i = 0
        n = len(traversal)
        while i < n:
            depth = 0
            while i < n and traversal[i] == '-':
                depth += 1
                i += 1
            value = 0
            while i < n and traversal[i].isdigit():
                value = value * 10 + int(traversal[i])
                i += 1
            tokens.append((depth, value))
        index = 0

        def build(depth):
            nonlocal index
            if index == len(tokens) or tokens[index][0] != depth:
                return None
            node = TreeNode(tokens[index][1])
            index += 1
            node.left = build(depth + 1)
            node.right = build(depth + 1)
            return node

        return build(0)

