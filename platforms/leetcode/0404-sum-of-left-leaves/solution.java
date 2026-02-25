class Solution {
    static int sum = 0;
    private void preOrder(char dir, TreeNode root){
        if(root == null){
            return;
        }
        if(root.left == null && root.right == null && dir == 'l'){
            sum += root.val;
            return;
        }

        preOrder('l', root.left);
        preOrder('r', root.right);
    }
    public int sumOfLeftLeaves(TreeNode root) {
        sum = 0;
        preOrder('c', root);
        return sum;
    }
}
