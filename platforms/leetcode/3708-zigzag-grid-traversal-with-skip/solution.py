class Solution(object):
    def zigzagTraversal(self, grid):
        result = []

        # Step 1: Zigzag traversal
        for i in range(len(grid)):
            if i % 2 == 0:
                result.extend(grid[i])
            else:
                result.extend(grid[i][::-1])

        # Step 2: Take alternate elements
        ans = []
        i = 0
        for res in result:
            if i % 2 == 0:
                ans.append(res)
            i += 1

        return ans
