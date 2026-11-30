class Solution:
    def allPossibleFBT(self, n: int) -> list[TreeNode | None]:
        memo = {}

        def build(size):
            if size in memo:
                return memo[size]
            if size == 1:
                trees = [TreeNode(0)]
            elif size % 2 == 0:
                trees = []
            else:
                trees = []
                for left_size in range(1, size, 2):
                    for left in build(left_size):
                        for right in build(size - 1 - left_size):
                            trees.append(TreeNode(0, left, right))
            memo[size] = trees
            return trees

        return build(n)

