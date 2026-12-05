class Solution {
public:
    int sumRootToLeaf(TreeNode* root) {
        int total = 0, curr = 0;
        for (TreeNode* node = root; node;) {
            if (__builtin_expect(!node->left, 0)) {
                curr = (curr << 1) | node->val;
                if (!node->right) total += curr;
                node = node->right;
            } else {
                TreeNode* prev = node->left;
                int steps = 1;
                while (prev->right && prev->right != node) {
                    prev = prev->right;
                    ++steps;
                }
                if (!prev->right) {
                    curr = (curr << 1) | node->val;
                    prev->right = node;
                    node = node->left;
                } else {
                    if (!prev->left) total += curr;
                    prev->right = nullptr;
                    curr >>= steps;
                    node = node->right;
                }
            }
        }
        return total;
    }
};
