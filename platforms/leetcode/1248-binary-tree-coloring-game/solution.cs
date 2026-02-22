public class Solution {
    private int leftSize, rightSize;

 public bool BtreeGameWinningMove(TreeNode root, int n, int x) {
        CountSubtree(root, x);

        int parentSide = n - (leftSize + rightSize + 1);
        int maxComp = Math.Max(leftSize, Math.Max(rightSize, parentSide));

        return maxComp > n / 2;
    }

private int CountSubtree(TreeNode node, int x) {
        if (node == null) return 0;

        int left = CountSubtree(node.left, x);
        int right = CountSubtree(node.right, x);

        if (node.val == x) {
            leftSize = left;
            rightSize = right;
        }

        return left + right + 1;
    }
}
