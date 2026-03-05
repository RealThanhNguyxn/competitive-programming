class Solution(object):
    def printTree(self, root):
        def get_height(node):
            return 1 + max(get_height(node.left), get_height(node.right)) if node else -1

        def fill(res, node, r, c, height):
            if not node:
                return
            res[r][c] = str(node.val)
            fill(res, node.left, r + 1, c - 2**(height - r - 1), height)
            fill(res, node.right, r + 1, c + 2**(height - r - 1), height)

        height = get_height(root)
        m, n = height + 1, 2**(height + 1) - 1
        res = [[""] * n for _ in range(m)]
        fill(res, root, 0, (n - 1) // 2, height)
        return res
