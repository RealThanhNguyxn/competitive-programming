class Solution:
    def lcaDeepestLeaves(self, root: TreeNode | None) -> TreeNode | None:
        parent = {root: None}
        depth = {root: 0}
        deepest = [root]
        stack = [root]
        while stack:
            node = stack.pop()
            for child in (node.left, node.right):
                if child is not None:
                    parent[child] = node
                    depth[child] = depth[node] + 1
                    stack.append(child)
                    if depth[child] > depth[deepest[0]]:
                        deepest = [child]
                    elif depth[child] == depth[deepest[0]]:
                        deepest.append(child)
        nodes = set(deepest)
        while len(nodes) > 1:
            nodes = {parent[node] for node in nodes}
        return nodes.pop()

