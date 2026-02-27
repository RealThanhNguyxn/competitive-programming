# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def averageOfLevels(self, root: Optional[TreeNode]) -> List[float]:

        levels = []

        def dfs(node,level):
            if not node:
                return

            if len(levels) == level:
                levels.append([])

            levels[level].append(node.val)

            dfs(node.left,level+1)
            dfs(node.right,level+1)
        
        dfs(root,0)

        ans = []
        
        for level in levels:
            s = 0
            amount = len(level)
            for l in level:
                s += l
            ans.append(s/amount)

        return ans
