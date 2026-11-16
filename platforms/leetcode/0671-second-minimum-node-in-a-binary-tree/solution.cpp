/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */
class Solution {
public:
    int findSecondMinimumValue(TreeNode* root) {
        int minimum = root->val;
        int secondMinimum = -1;
        search(root, minimum, secondMinimum);
        return secondMinimum;
    }

private:
    void search(TreeNode* node, int minimum, int& secondMinimum) {
        if (node == nullptr) {
            return;
        }
        if (node->val > minimum) {
            if (secondMinimum == -1 || node->val < secondMinimum) {
                secondMinimum = node->val;
            }
            return;
        }
        search(node->left, minimum, secondMinimum);
        search(node->right, minimum, secondMinimum);
    }
};
