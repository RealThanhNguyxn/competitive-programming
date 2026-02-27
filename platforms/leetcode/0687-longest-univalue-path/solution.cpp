/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int longestUnivaluePath(TreeNode* root) {
        int ans = 0;
        dfs(root, ans);
        return ans;
    }

private:
    // Returns longest downward univalue path from 'node'
    int dfs(TreeNode* node, int &ans) {
        if (!node) return 0;
        
        int leftLen = dfs(node->left, ans);
        int rightLen = dfs(node->right, ans);

        int leftArrow = 0, rightArrow = 0;

        if (node->left && node->left->val == node->val)
            leftArrow = leftLen + 1;
        if (node->right && node->right->val == node->val)
            rightArrow = rightLen + 1;

        ans = max(ans, leftArrow + rightArrow);
        return max(leftArrow, rightArrow);
    }
};
