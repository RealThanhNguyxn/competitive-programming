/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode() {}
 *     TreeNode(int val) { this.val = val; }
 *     TreeNode(int val, TreeNode left, TreeNode right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    public int rob(TreeNode root) {
        HashMap<String,Integer> dp = new HashMap<>();
        return solve(root, true, dp);
    }

    public int solve(TreeNode root, boolean can, HashMap<String,Integer> dp){
        if(root == null) return 0;

        String key = root + "-" + can;
        if(dp.containsKey(key)) return dp.get(key);

        int ans;

        if(can){
            int rob = root.val 
                    + solve(root.left, false, dp) 
                    + solve(root.right, false, dp);

            int skip = solve(root.left, true, dp) 
                     + solve(root.right, true, dp);

            ans = Math.max(rob, skip);
        } else {
            ans = solve(root.left, true, dp) 
                + solve(root.right, true, dp);
        }

        dp.put(key, ans);
        return ans;
    }
}
