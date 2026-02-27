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
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        // Base case: found insertion point
        if (root == nullptr) {
            return new TreeNode(val);
        }
        
        // If val is less than current node, insert into left subtree
        if (val < root->val) {
            root->left = insertIntoBST(root->left, val);
        }
        // Otherwise insert into right subtree
        else {
            root->right = insertIntoBST(root->right, val);
        }
        
        return root;
    }
};
