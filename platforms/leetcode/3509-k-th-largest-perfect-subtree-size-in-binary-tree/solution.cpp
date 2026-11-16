class Solution {
    public:
    int kthLargestPerfectSubtree(TreeNode* root, int k) {
    collect(root);
    if (int(sizes.size()) < k) {
    return -1;
    }
    nth_element(sizes.begin(), sizes.begin() + k - 1, sizes.end(), greater<int>());
    return sizes[k - 1];
    }
    private:
    vector<int> sizes;
    int collect(TreeNode* node) {
    if (node == nullptr) {
    return 0;
    }
    int leftHeight = collect(node->left);
    int rightHeight = collect(node->right);
    if (leftHeight < 0 || rightHeight < 0 || leftHeight != rightHeight) {
    return -1;
    }
    int height = leftHeight + 1;
    sizes.push_back(int((1LL << height) - 1));
    return height;
    }
    };
