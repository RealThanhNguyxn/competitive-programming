func sumRootToLeaf(root *TreeNode) int {
    total, curr := 0, 0
    node := root

    for node != nil {
        if node.Left == nil {
            curr = (curr << 1) | node.Val
            if node.Right == nil {
                total += curr
            }
            node = node.Right
        } else {
            prev := node.Left
            steps := 1

            for prev.Right != nil && prev.Right != node {
                prev = prev.Right
                steps++
            }

            if prev.Right == nil {
                curr = (curr << 1) | node.Val
                prev.Right = node
                node = node.Left
            } else {
                if prev.Left == nil {
                    total += curr
                }
                prev.Right = nil
                curr >>= steps
                node = node.Right
            }
        }
    }

    return total
}
