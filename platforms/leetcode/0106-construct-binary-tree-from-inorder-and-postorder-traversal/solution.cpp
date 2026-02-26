/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        int n = inorder.size();
        for (int i = 0; i < n; ++i) {
            idx[inorder[i]] = i;
        }
        return helper(postorder, 0, n - 1, 0, n - 1);
    }

private:
    unordered_map<int,int> idx;
    
    TreeNode* helper(vector<int>& post, int pl, int pr, int il, int ir) {
        if (pl > pr || il > ir) return nullptr;

        int rootVal = post[pr];
        TreeNode* root = new TreeNode(rootVal);

        int i = idx[rootVal];
        int leftSize = i - il;

        root->left = helper(post, pl, pl + leftSize - 1, il, i - 1);
        root->right = helper(post, pl + leftSize, pr - 1, i + 1, ir);

        return root;
    }
};
