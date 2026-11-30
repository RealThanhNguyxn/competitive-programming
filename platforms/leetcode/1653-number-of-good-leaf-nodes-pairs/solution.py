import sys


class Solution:
    def countPairs(self, root: TreeNode | None, distance: int) -> int:
        sys.setrecursionlimit(10000)
        answer = 0

        def dfs(node):
            nonlocal answer
            if node is None:
                return []
            if node.left is None and node.right is None:
                return [1]
            left = dfs(node.left)
            right = dfs(node.right)
            for a in left:
                for b in right:
                    if a + b <= distance:
                        answer += 1
            return [d + 1 for d in left + right if d + 1 <= distance]

        dfs(root)
        return answer

